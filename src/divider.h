#ifndef RT_TESTFW_DIVIDER_H
#define RT_TESTFW_DIVIDER_H

// Measure-and-scale arithmetic for the 12 V sense line on A0.
//
// The board divides the input by three (R1 = 10k, R2 = 5k1) into the ADC's
// 0-5 V range. Nothing here includes Arduino.h, so the host build compiles the
// same code the sketch runs.

namespace rt {

constexpr float kAdcReferenceVolts = 5.0f;
constexpr float kAdcFullScale = 1024.0f;
constexpr float kDividerRatio = 3.0f;

// Volts at the divider output for one raw sample: Vout = ADC * 5.0 / 1024.
float sensorVolts(int rawAdc);

// Volts at the measured input: Vin = Vout * 3.0.
float inputVolts(int rawAdc);

} // namespace rt

#endif
