#pragma once
#include <iostream>
#include <string>

static int _pass = 0, _fail = 0;

#define ASSERT_EQ(a, b) do { \
    if ((a) == (b)) { ++_pass; } \
    else { ++_fail; \
      std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  expected [" << (b) << "] got [" << (a) << "]\n"; } \
} while(0)

#define ASSERT_TRUE(x)  ASSERT_EQ(!!(x), true)
#define ASSERT_FALSE(x) ASSERT_EQ(!!(x), false)

#define ASSERT_NEAR(a, b, eps) do { \
    double _a=(a), _b=(b); \
    if ((_a-_b)<(eps) && (_b-_a)<(eps)) { ++_pass; } \
    else { ++_fail; \
      std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
                << "  " << _a << " not near " << _b << " (eps=" << (eps) << ")\n"; } \
} while(0)

inline void print_test_results() {
    std::cout << "\n=== Test Results: "
              << _pass << " passed, " << _fail << " failed ===\n";
    if (_fail > 0) std::cout << "SOME TESTS FAILED\n";
    else           std::cout << "ALL TESTS PASSED\n";
}
