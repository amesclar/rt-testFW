#include "divider.h"

namespace rt {

float sensorVolts(int rawAdc) {
  return static_cast<float>(rawAdc) * kAdcReferenceVolts / kAdcFullScale;
}

float inputVolts(int rawAdc) {
  return sensorVolts(rawAdc) * kDividerRatio;
}

} // namespace rt
