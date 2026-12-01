#include "mmss.h"
#include "test_support.h"

namespace {

// The four boundaries the ticket names, plus the two steps a cycle shows.
void mmssBoundaries() {
  CHECK(rt::displayValue(0) == 0);       // 00:00
  CHECK(rt::displayValue(599) == 959);   // 09:59
  CHECK(rt::displayValue(600) == 1000);  // 10:00
  CHECK(rt::displayValue(3599) == 5959); // 59:59
  CHECK(rt::displayValue(60) == 100);
  CHECK(rt::displayValue(300) == 500);
}

void mmssPartsAgreeWithTheValue() {
  CHECK(rt::minutesOf(0) == 0);
  CHECK(rt::secondsOf(0) == 0);
  CHECK(rt::minutesOf(599) == 9);
  CHECK(rt::secondsOf(599) == 59);
  CHECK(rt::minutesOf(600) == 10);
  CHECK(rt::secondsOf(600) == 0);
  for (uint32_t seconds = 0; seconds <= 3599; seconds += 61) {
    CHECK(rt::displayValue(seconds) ==
          static_cast<uint16_t>(rt::minutesOf(seconds) * 100U +
                                rt::secondsOf(seconds)));
  }
}

// The display specification gives the colon bit as 0b01000000.
void colonMaskIsTheSpecifiedSegment() {
  CHECK(rt::kColonMask == 0b01000000);
  CHECK(rt::kColonMask == 64);
}

} // namespace

void runMmssTests() {
  mmssBoundaries();
  mmssPartsAgreeWithTheValue();
  colonMaskIsTheSpecifiedSegment();
}
