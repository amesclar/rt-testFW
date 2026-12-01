#ifndef RT_TESTFW_CYCLE_H
#define RT_TESTFW_CYCLE_H

#include <stdint.h>

// The automated cycle: the 1, 2, 3 and 5 minute tests one after another, five
// seconds apart, repeated a hundred times. The module owns no clock and no
// pin: it is handed millis() values and returns what happened as one event,
// and the sketch does the printing, the pulses and the display.

namespace rt {

constexpr uint8_t kStepCount = 4;
constexpr uint16_t kStepDurationsSeconds[kStepCount] = {60, 120, 180, 300};
constexpr uint8_t kStepSequences[kStepCount] = {1, 2, 3, 5};
// Output pins that pulse the SUT's 1, 2, 3 and 5 minute buttons.
constexpr uint8_t kStepPins[kStepCount] = {2, 7, 8, 12};

constexpr uint8_t kCycleRepeat = 100;
constexpr uint32_t kWaitBetweenTestsMs = 5000;
constexpr uint16_t kButtonPulseMs = 400;
constexpr uint32_t kSecondMs = 1000;

enum CycleEventKind : uint8_t {
  kCycleEventNone = 0,
  kCycleEventTestBegin,
  kCycleEventTestTick,
  kCycleEventTestEnd,
  kCycleEventSequenceComplete,
  kCycleEventEnd,
};

struct CycleEvent {
  CycleEventKind kind = kCycleEventNone;
  uint8_t step = 0;
  uint8_t iteration = 0;
  uint8_t pulsePin = 0; // 0 when this event drives no pin
  uint16_t durationSeconds = 0;
  uint16_t remainingSeconds = 0;
  uint32_t elapsedSeconds = 0;
};

struct CycleState {
  bool running = false;
  bool testRunning = false;
  bool waiting = false;
  bool pendingStep = false;
  bool pendingEnd = false;
  uint8_t iteration = 0;
  uint8_t step = 0;
  uint32_t testStartMs = 0;
  uint32_t lastTickMs = 0;
  uint32_t waitStartMs = 0;
  uint32_t elapsedSeconds = 0;
  uint16_t durationSeconds = 0;
};

// Starts iteration 1 at the first step and returns the event for that test.
CycleEvent beginCycle(CycleState &state, uint32_t nowMs);

// Advances the cycle to nowMs. Returns kCycleEventNone when nothing is due.
CycleEvent pollCycle(CycleState &state, uint32_t nowMs);

} // namespace rt

#endif
