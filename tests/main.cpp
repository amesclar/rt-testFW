#include <cstdio>

#include "test_support.h"

void runDividerTests();
void runMmssTests();
void runJunitTests();
void runCycleTests();

int main() {
  runDividerTests();
  runMmssTests();
  runJunitTests();
  runCycleTests();

  std::printf("%d checks, %d failures\n", rt_test::checks(),
              rt_test::failures());
  return rt_test::failures() == 0 ? 0 : 1;
}
