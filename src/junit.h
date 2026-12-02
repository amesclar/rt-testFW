#ifndef RT_TESTFW_JUNIT_H
#define RT_TESTFW_JUNIT_H

#include <stddef.h>
#include <stdint.h>

// The JUnit XML the serial log carries, one record per line. Each writer
// formats a complete element into the caller's buffer and returns the number
// of characters it needs, like snprintf; a negative return means the buffer
// was too small and nothing usable was written.

namespace rt {

// Longest record is a TestStart line of about 105 characters.
constexpr size_t kJunitLineMax = 128;

int writeSuiteOpen(char *out, size_t size);
int writeSuiteClose(char *out, size_t size);
int writeCycleStart(char *out, size_t size, uint16_t iterations);
int writeTestStart(char *out, size_t size, uint8_t sequence, uint8_t iteration,
                   uint16_t durationSeconds);
int writeTestEnd(char *out, size_t size, uint8_t sequence, uint8_t iteration,
                 uint32_t elapsedSeconds);
int writeSequenceComplete(char *out, size_t size, uint8_t iteration);
int writeCycleEnd(char *out, size_t size);
int writeVoltageStart(char *out, size_t size, uint32_t elapsedSeconds);
int writeVoltageEnd(char *out, size_t size, uint32_t elapsedSeconds,
                    uint32_t durationMs, float peakVolts);

} // namespace rt

#endif
