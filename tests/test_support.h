#ifndef RT_TESTFW_TEST_SUPPORT_H
#define RT_TESTFW_TEST_SUPPORT_H

#include <cstdio>

// A plain assert-based runner. A case is a function: it returns normally when
// it passes, and the macros below record a failure and carry on, so one run
// reports every broken case. Nothing here opens a port, a socket or a file.

namespace rt_test {

inline int &checks() {
  static int count = 0;
  return count;
}

inline int &failures() {
  static int count = 0;
  return count;
}

inline void fail(const char *suite, const char *expression, const char *file,
                 int line) {
  std::printf("FAIL %s: %s (%s:%d)\n", suite, expression, file, line);
  ++failures();
}

} // namespace rt_test

#define CHECK(condition)                                                       \
  do {                                                                         \
    ++rt_test::checks();                                                       \
    if (!(condition)) {                                                        \
      rt_test::fail(__func__, #condition, __FILE__, __LINE__);                 \
    }                                                                          \
  } while (0)

#define CHECK_NEAR(want, got, tolerance)                                       \
  do {                                                                         \
    ++rt_test::checks();                                                       \
    const double wantValue = (want);                                           \
    const double gotValue = (got);                                             \
    const double slack = (tolerance);                                          \
    if (!((gotValue - wantValue) <= slack &&                                   \
          (wantValue - gotValue) <= slack)) {                                  \
      rt_test::fail(__func__, #got " within " #tolerance " of " #want,         \
                    __FILE__, __LINE__);                                       \
    }                                                                          \
  } while (0)

#endif
