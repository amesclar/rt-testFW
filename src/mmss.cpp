#include "mmss.h"

namespace rt {

uint8_t minutesOf(uint32_t secondsRemaining) {
  return static_cast<uint8_t>((secondsRemaining / 60U) % 100U);
}

uint8_t secondsOf(uint32_t secondsRemaining) {
  return static_cast<uint8_t>(secondsRemaining % 60U);
}

uint16_t displayValue(uint32_t secondsRemaining) {
  return static_cast<uint16_t>(minutesOf(secondsRemaining) * 100U +
                               secondsOf(secondsRemaining));
}

} // namespace rt
