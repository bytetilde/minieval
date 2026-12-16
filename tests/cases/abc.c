#include "tests.h"

TEST("pass", "pass") {
  TEST_SUCCESS();
}
TEST("fail", "fail") {
  TEST_CHECK("fail");
}
