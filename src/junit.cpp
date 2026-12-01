#include "junit.h"

#include <stdio.h>

namespace rt {
namespace {

int finish(int written, size_t size) {
  if (written < 0 || static_cast<size_t>(written) >= size) {
    return -1;
  }
  return written;
}

// Serial.print(float, 2) rounds to hundredths, but avr-libc's printf has no
// %f, so the value is split into whole hundredths and printed as integers.
void splitHundredths(float volts, long *whole, long *hundredths) {
  if (volts < 0.0f) {
    volts = 0.0f;
  }
  const long centi = static_cast<long>(volts * 100.0f + 0.5f);
  *whole = centi / 100;
  *hundredths = centi % 100;
}

} // namespace

int writeSuiteOpen(char *out, size_t size) {
  return finish(
      snprintf(out, size, "<testsuite name=\"RegattaTimerAutomatedTest\">"),
      size);
}

int writeSuiteClose(char *out, size_t size) {
  return finish(snprintf(out, size, "</testsuite>"), size);
}

int writeCycleStart(char *out, size_t size, uint16_t iterations) {
  return finish(snprintf(out, size,
                         "<testcase classname=\"AutoCycleStart\" "
                         "iterations=\"%u\" type=\"CycleStart\"/>",
                         static_cast<unsigned>(iterations)),
                size);
}

int writeTestStart(char *out, size_t size, uint8_t sequence, uint8_t iteration,
                   uint16_t durationSeconds) {
  return finish(
      snprintf(out, size,
               "<testcase classname=\"TestStart\" testsequence=\"%u\" "
               "iteration=\"%u\" elapsed=\"0\" type=\"Start\" "
               "duration=\"%u\"/>",
               static_cast<unsigned>(sequence),
               static_cast<unsigned>(iteration),
               static_cast<unsigned>(durationSeconds)),
      size);
}

int writeTestEnd(char *out, size_t size, uint8_t sequence, uint8_t iteration,
                 uint32_t elapsedSeconds) {
  return finish(snprintf(out, size,
                         "<testcase classname=\"TestEnd\" testsequence=\"%u\" "
                         "iteration=\"%u\" elapsed=\"%lu\" type=\"End\"/>",
                         static_cast<unsigned>(sequence),
                         static_cast<unsigned>(iteration),
                         static_cast<unsigned long>(elapsedSeconds)),
                size);
}

int writeSequenceComplete(char *out, size_t size, uint8_t iteration) {
  return finish(snprintf(out, size,
                         "<testcase classname=\"SequenceComplete\" "
                         "iteration=\"%u\"/>",
                         static_cast<unsigned>(iteration)),
                size);
}

int writeCycleEnd(char *out, size_t size) {
  return finish(snprintf(out, size,
                         "<testcase classname=\"AutoCycleEnd\" "
                         "type=\"CycleEnd\"/>"),
                size);
}

int writeVoltageStart(char *out, size_t size, uint32_t elapsedSeconds) {
  return finish(snprintf(out, size,
                         "<testcase classname=\"VoltageMonitor\" "
                         "elapsedSec=\"%lu\" type=\"VoltageStart\"/>",
                         static_cast<unsigned long>(elapsedSeconds)),
                size);
}

int writeVoltageEnd(char *out, size_t size, uint32_t elapsedSeconds,
                    uint32_t durationMs, float peakVolts) {
  long whole = 0;
  long hundredths = 0;
  splitHundredths(peakVolts, &whole, &hundredths);
  return finish(snprintf(out, size,
                         "<testcase classname=\"VoltageMonitor\" "
                         "elapsedSec=\"%lu\" durationMs=\"%lu\" "
                         "peakVoltage=\"%ld.%02ld\" type=\"VoltageEnd\"/>",
                         static_cast<unsigned long>(elapsedSeconds),
                         static_cast<unsigned long>(durationMs), whole,
                         hundredths),
                size);
}

} // namespace rt
