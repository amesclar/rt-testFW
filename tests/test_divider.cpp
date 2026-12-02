#include "divider.h"
#include "test_support.h"

namespace {

// docs/walkthrough.md records the two stimulus points: 5 V arrives at an A0
// raw near 344 and 9 V at 617-620, with R1 = 10k and R2 = 5k1 dividing the
// input by three into the ADC's 0-5 V range.
void dividerMatchesTheWalkthroughStimulusPoints() {
  CHECK_NEAR(5.0, rt::inputVolts(344), 0.06);
  CHECK_NEAR(1.68, rt::sensorVolts(344), 0.01);
  CHECK_NEAR(9.0, rt::inputVolts(617), 0.1);
  CHECK_NEAR(9.0, rt::inputVolts(620), 0.12);
}

// Both ends of the 10-bit converter.
void dividerSpansTheAdcRange() {
  CHECK_NEAR(0.0, rt::sensorVolts(0), 1e-9);
  CHECK_NEAR(0.0, rt::inputVolts(0), 1e-9);
  CHECK_NEAR(4.995, rt::sensorVolts(1023), 1e-3);
  CHECK_NEAR(14.985, rt::inputVolts(1023), 1e-3);
}

// The measured input is exactly the divider output times three.
void dividerRatioIsThree() {
  for (int raw = 0; raw <= 1023; raw += 137) {
    CHECK_NEAR(rt::sensorVolts(raw) * rt::kDividerRatio, rt::inputVolts(raw),
               1e-6);
  }
  CHECK(rt::kAdcReferenceVolts == 5.0f);
  CHECK(rt::kAdcFullScale == 1024.0f);
}

} // namespace

void runDividerTests() {
  dividerMatchesTheWalkthroughStimulusPoints();
  dividerSpansTheAdcRange();
  dividerRatioIsThree();
}
