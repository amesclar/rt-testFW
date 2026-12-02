// Gemini
// 20251202-092639
#include <Arduino.h>
#include <TM1637Display.h>

#include "src/cycle.h"
#include "src/divider.h"
#include "src/junit.h"
#include "src/mmss.h"
#include "src/version.h"

// ==========================================
// Configuration & Pin Definitions
// ==========================================

// --- Configuration ---
#define BAUD_RATE 115200
#define CLK_PIN 3
#define DIO_PIN 5

// Monitoring Inputs
#define BTN_TEST_INITIATE_PIN 6
#define VOLTAGE_SENSOR_PIN A0

// Voltage Measurement Configuration
// R1 = 10k, R2 = 5.1k. Spec assumes multiplier of 3.0.
#define VOLTAGE_LOG_THRESHOLD 1.0
#define MIN_VOLTAGE_DURATION_MS 10
#define VOLTAGE_HOLD_DURATION_MS 50

// Test Timing Configuration
#define DEBOUNCE_DELAY_MS 50

// The four output pins, their durations, their sequence identifiers and every
// other timing constant live in src/cycle.h, beside the state machine that
// drives them. The divider arithmetic is in src/divider.h, the display
// encoding in src/mmss.h and the serial records in src/junit.h.

// ==========================================
// Global Objects and Variables
// ==========================================

TM1637Display display(CLK_PIN, DIO_PIN);

rt::CycleState cycle;
char line[rt::kJunitLineMax]; // one serial record, formatted then printed

// Voltage Monitoring State Variables
bool isVoltageHigh = false;
unsigned long voltageHighStartTime = 0;
unsigned long lastVoltageHighTime = 0; // Last time we saw a sample > threshold
float voltageHighPeakValue = 0.0; // Track peak voltage during the high event
bool voltageStartLogged = false;  // Prevent multiple start logs for one event

// Output Pulse State
bool buttonPulseActive = false;
int buttonPulsingPin = -1;
unsigned long buttonPulseStartTime = 0;
bool debugRawMode = false; // Flag for continuous ADC debug

// ==========================================
// Forward Declarations
// ==========================================
void startAutoCycle();
void applyCycleEvent(const rt::CycleEvent &event);
void handleCycle(unsigned long nowMs);
void startButtonPulse(int pin);
void handleButtonPulse();
float measureVoltage();
void updateDisplay(uint32_t secondsRemaining);
void monitorVoltage(unsigned long currentMillis);
void handleTestButton(unsigned long currentMillis);
void handleSerialCommands();
void printLine(const char *text);

// ==========================================
// Setup
// ==========================================
void setup() {
  Serial.begin(BAUD_RATE);
  while (!Serial) {
    ; // Wait for serial port to connect.
  }

  // Initialize Pins
  pinMode(BTN_TEST_INITIATE_PIN, INPUT_PULLUP);
  pinMode(VOLTAGE_SENSOR_PIN, INPUT);

  // Initialize Outputs. Set HIGH initially because SUT is Active LOW (triggers
  // on LOW with internal pull-ups). Current logic: Idle = HIGH, Active = LOW.
  for (uint8_t step = 0; step < rt::kStepCount; step++) {
    digitalWrite(rt::kStepPins[step], HIGH);
    pinMode(rt::kStepPins[step], OUTPUT);
  }

  // Initialize Display
  display.setBrightness(0x0f); // Maximum brightness
  updateDisplay(0);

  Serial.print(F("Regatta Timer Test Framework Ready v"));
  Serial.println(F(RT_TESTFW_VERSION));
}

// ==========================================
// Main Loop
// ==========================================
void loop() {
  const unsigned long currentMillis = millis();

  // 1. Continuous Voltage Monitoring
  // This runs every loop iteration to capture duration accurately.
  monitorVoltage(currentMillis);

  // 2. Check Test Initiate Button (Pin 6)
  handleTestButton(currentMillis);

  // 3. Handle Automated Cycle State Machine
  if (cycle.running) {
    handleCycle(currentMillis);
  }

  // 4. Handle Output Pulse (Non-blocking)
  if (buttonPulseActive) {
    handleButtonPulse();
  }

  // 5. Serial Commands
  handleSerialCommands();

  // 6. Raw Debug Continuous Print (Every 250ms)
  static unsigned long lastDebugPrint = 0;
  if (debugRawMode && (currentMillis - lastDebugPrint >= 250)) {
    lastDebugPrint = currentMillis;
    int raw = analogRead(VOLTAGE_SENSOR_PIN);
    Serial.print(F("A0 Raw: "));
    Serial.println(raw);
  }
}

// ==========================================
// Helper Functions
// ==========================================

// Initiates the entire multi-iteration test process
void startAutoCycle() {
  rt::writeSuiteOpen(line, sizeof line);
  printLine(line);
  rt::writeCycleStart(line, sizeof line, rt::kCycleRepeat);
  printLine(line);

  // Reset voltage state for the start of a new auto cycle
  isVoltageHigh = false;
  voltageHighStartTime = 0;
  lastVoltageHighTime = 0;
  voltageHighPeakValue = 0.0;
  voltageStartLogged = false;

  // Kick off the first test immediately
  applyCycleEvent(rt::beginCycle(cycle, millis()));
}

// Asks the state machine what is due and carries out the one thing it reports
void handleCycle(unsigned long nowMs) {
  applyCycleEvent(rt::pollCycle(cycle, nowMs));
}

// Prints the record an event stands for, and drives the pin or the display
void applyCycleEvent(const rt::CycleEvent &event) {
  switch (event.kind) {
  case rt::kCycleEventTestBegin:
    rt::writeTestStart(line, sizeof line, rt::kStepSequences[event.step],
                       event.iteration, event.durationSeconds);
    printLine(line);

    // Initiate button press to trigger target device (Non-blocking)
    startButtonPulse(event.pulsePin);

    // Reset voltage peak but keep state if already high
    const float voltsNow = measureVoltage();
    voltageHighPeakValue = (voltsNow > 0.0f) ? voltsNow : 0.0f;
    voltageStartLogged = false;

    updateDisplay(event.durationSeconds);
    break;

  case rt::kCycleEventTestTick:
    updateDisplay(event.remainingSeconds);
    break;

  case rt::kCycleEventTestEnd:
    updateDisplay(event.remainingSeconds);
    rt::writeTestEnd(line, sizeof line, rt::kStepSequences[event.step],
                     event.iteration, event.elapsedSeconds);
    printLine(line);
    break;

  case rt::kCycleEventSequenceComplete:
    rt::writeSequenceComplete(line, sizeof line, event.iteration);
    printLine(line);
    break;

  case rt::kCycleEventEnd:
    rt::writeCycleEnd(line, sizeof line);
    printLine(line);
    rt::writeSuiteClose(line, sizeof line);
    printLine(line);
    updateDisplay(0);
    break;

  case rt::kCycleEventNone:
  default:
    break;
  }
}

// Monitors the horn voltage and logs each event it sees
void monitorVoltage(unsigned long currentMillis) {
  const float currentVoltage = measureVoltage();

  if (currentVoltage > VOLTAGE_LOG_THRESHOLD) {
    lastVoltageHighTime = currentMillis; // Update the last sample time
    if (!isVoltageHigh) {
      // Transition detected: Voltage went from LOW to HIGH
      isVoltageHigh = true;
      voltageHighStartTime = currentMillis;
      voltageHighPeakValue = currentVoltage; // Initialize peak value
      voltageStartLogged = false;
    } else if (currentVoltage > voltageHighPeakValue) {
      // Voltage is already high, update peak if current is higher
      voltageHighPeakValue = currentVoltage;
    }

    // Proactive "Start" log to debug resets during the buzzer event
    if (!voltageStartLogged) {
      rt::writeVoltageStart(line, sizeof line, cycle.elapsedSeconds);
      printLine(line);
      voltageStartLogged = true;
    }
  } else if (isVoltageHigh) {
    // Check if the hold duration has expired (to bridge PWM gaps)
    if (currentMillis - lastVoltageHighTime >= VOLTAGE_HOLD_DURATION_MS) {
      // Transition detected: Voltage stayed LOW long enough (Event ended)
      isVoltageHigh = false;
      const unsigned long totalEventDuration =
          lastVoltageHighTime - voltageHighStartTime;

      // Log the event if its effective duration meets the minimum threshold
      if (totalEventDuration >= MIN_VOLTAGE_DURATION_MS) {
        rt::writeVoltageEnd(line, sizeof line, cycle.elapsedSeconds,
                            totalEventDuration, voltageHighPeakValue);
        printLine(line);
      }
    }
  }
}

// Edge-detection (Falling Edge) to prevent auto-start if button is stuck LOW
void handleTestButton(unsigned long currentMillis) {
  static int lastButtonRead = HIGH; // Assume HIGH (not pressed) initially
  static unsigned long lastDebounceTime = 0;
  static int validButtonState = HIGH; // The stable, debounced state
  static bool waitingForRelease =
      true; // Safety: Require a HIGH state before first trigger

  const int currentButtonRead = digitalRead(BTN_TEST_INITIATE_PIN);

  // If the switch changed, reset the debouncing timer
  if (currentButtonRead != lastButtonRead) {
    lastDebounceTime = currentMillis;
  }
  lastButtonRead = currentButtonRead;

  // If stable for DEBOUNCE_DELAY_MS, update the valid state
  if ((currentMillis - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
    if (currentButtonRead != validButtonState) {
      validButtonState = currentButtonRead;

      if (waitingForRelease) {
        // Button is released, ready to accept a press
        if (validButtonState == HIGH) {
          waitingForRelease = false;
        }
      } else if (validButtonState == LOW && !cycle.running) {
        // Falling Edge detected (HIGH -> LOW)
        startAutoCycle();
      }
    }
  }
}

void handleSerialCommands() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if ((cmd == 's' || cmd == 'S') && !cycle.running) {
      startAutoCycle();
    }
    if (cmd == 'd' || cmd == 'D') {
      debugRawMode = !debugRawMode;
      if (debugRawMode)
        Serial.println(F("--- Raw Debug ON ---"));
      else
        Serial.println(F("--- Raw Debug OFF ---"));
    }
  }
}

// Simulates a momentary button press by pulsing an output pin LOW
// NOTE: SUT is Active LOW (with pull-ups), so we Pulse LOW from HIGH
void startButtonPulse(int pin) {
  if (buttonPulseActive) {
    // If a pulse is already active, finish it immediately before starting a new
    // one
    digitalWrite(buttonPulsingPin, HIGH);
  }
  buttonPulsingPin = pin;
  buttonPulseActive = true;
  buttonPulseStartTime = millis();
  digitalWrite(pin, LOW);
}

// Monitors and ends the button pulse after specified duration
void handleButtonPulse() {
  if (millis() - buttonPulseStartTime >= rt::kButtonPulseMs) {
    digitalWrite(buttonPulsingPin, HIGH);
    buttonPulseActive = false;
  }
}

// Measures voltage on A0 using spec formula
float measureVoltage() {
  return rt::inputVolts(analogRead(VOLTAGE_SENSOR_PIN));
}

// Helper to format and show time on TM1637
void updateDisplay(uint32_t secondsRemaining) {
  display.showNumberDecEx(rt::displayValue(secondsRemaining), rt::kColonMask,
                          true);
}

void printLine(const char *text) {
  Serial.println(text);
}
