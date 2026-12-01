#ifndef RT_TESTFW_MMSS_H
#define RT_TESTFW_MMSS_H

#include <stdint.h>

// The TM1637 shows MM:SS as one decimal number with a separately addressed
// colon: the display specification defines the value as minutes * 100 +
// seconds and the colon as segment bit 0b01000000.

namespace rt {

constexpr uint8_t kColonMask = 0b01000000;

// Whole minutes 0-99 (MM:SS never needs more than two digits).
uint8_t minutesOf(uint32_t secondsRemaining);

// Seconds 0-59.
uint8_t secondsOf(uint32_t secondsRemaining);

// The number handed to the display: minutes * 100 + seconds.
uint16_t displayValue(uint32_t secondsRemaining);

} // namespace rt

#endif
