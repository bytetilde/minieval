#include "minieval/value.h"
#include "minieval/wrapmath.h"
#include "tests.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

TEST("constructors and predicates", "value/constructors") {
  me_value_t values[] = {me_value_nil(), me_value_bool(true), me_value_int(-42),
                         me_value_float(1.5), me_value_no_value()};
  for(int i = 0; i < 5; ++i) {
    TEST_ASSERT(me_value_is_nil(values[i]) == (i == 0), "nil predicate");
    TEST_ASSERT(me_value_is_bool(values[i]) == (i == 1), "bool predicate");
    TEST_ASSERT(me_value_is_int(values[i]) == (i == 2), "int predicate");
    TEST_ASSERT(me_value_is_float(values[i]) == (i == 3), "float predicate");
    TEST_ASSERT(me_value_is_no_value(values[i]) == (i == 4), "no-value predicate");
    TEST_ASSERT(me_value_is_numeric(values[i]) == (i == 2 || i == 3), "numeric predicate");
  }
  TEST_ASSERT(values[1].as.b && values[2].as.i == -42 && values[3].as.f == 1.5, "payloads");
  TEST_ASSERT(me_value_no_value_i_container(-3).as.i == -3, "integer container");
  TEST_ASSERT(me_value_no_value_f_container(2.5).as.f == 2.5, "float container");
  TEST_ASSERT(me_value_no_value_b_container(true).as.b, "boolean container");
  TEST_SUCCESS();
}
TEST("scalar conversions", "value/conversion") {
  TEST_ASSERT(!me_value_to_bool(me_value_nil()).as.b, "nil is false");
  TEST_ASSERT(!me_value_to_bool(me_value_float(NAN)).as.b, "NaN is false");
  TEST_ASSERT(!me_value_to_bool(me_value_float(-0.0)).as.b, "negative zero is false");
  TEST_ASSERT(me_value_to_bool(me_value_int(-1)).as.b, "nonzero integer is true");
  TEST_ASSERT(me_value_to_bool(me_value_float(INFINITY)).as.b, "infinity is true");
  TEST_ASSERT(me_value_is_no_value(me_value_to_bool(me_value_no_value())),
              "invalid bool conversion");
  TEST_ASSERT(me_value_to_int(me_value_bool(true)).as.i == 1, "boolean to integer");
  TEST_ASSERT(me_value_to_int(me_value_float(-3.9)).as.i == -3, "truncate toward zero");
  TEST_ASSERT(me_value_to_int(me_value_float(-0x1p63)).as.i == INT64_MIN, "minimum integer");
  me_value_t v = me_value_to_int(me_value_float(0x1p63));
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 1, "integer overflow");
  v = me_value_to_int(me_value_float(NAN));
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 1, "NaN to integer");
  v = me_value_to_int(me_value_nil());
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 0, "integer type error");
  TEST_ASSERT(me_value_to_float(me_value_int(-12)).as.f == -12.0, "integer to float");
  TEST_ASSERT(me_value_to_float(me_value_bool(true)).as.f == 1.0, "boolean to float");
  TEST_ASSERT(me_value_is_no_value(me_value_to_float(me_value_nil())), "float type error");
  TEST_ASSERT(me_value_not(me_value_int(0)) && !me_value_not(me_value_int(1)), "logical not");
  TEST_SUCCESS();
}
TEST("wrapping arithmetic", "value/arithmetic/wrapping") {
  TEST_ASSERT(me_wrap_add(INT64_MAX, 1) == INT64_MIN, "wrap add");
  TEST_ASSERT(me_wrap_sub(INT64_MIN, 1) == INT64_MAX, "wrap subtract");
  TEST_ASSERT(me_wrap_mul(INT64_MAX, 2) == -2, "wrap multiply");
  TEST_ASSERT(me_wrap_neg(INT64_MIN) == INT64_MIN, "wrap negate");
  TEST_ASSERT(me_value_add(me_value_int(INT64_MAX), me_value_int(1)).as.i == INT64_MIN, "add");
  TEST_ASSERT(me_value_sub(me_value_int(INT64_MIN), me_value_int(1)).as.i == INT64_MAX, "subtract");
  TEST_ASSERT(me_value_mul(me_value_int(INT64_MAX), me_value_int(2)).as.i == -2, "multiply");
  TEST_ASSERT(me_value_neg(me_value_int(INT64_MIN)).as.i == INT64_MIN, "negate");
  me_value_t v = me_value_add(me_value_int(2), me_value_float(0.5));
  TEST_ASSERT(me_value_is_float(v) && v.as.f == 2.5, "mixed addition");
  v = me_value_div(me_value_int(7), me_value_int(2));
  TEST_ASSERT(me_value_is_float(v) && v.as.f == 3.5, "division returns float");
  TEST_ASSERT(isinf(me_value_div(me_value_int(1), me_value_int(0)).as.f), "float division by zero");
  TEST_ASSERT(me_value_is_no_value(me_value_mul(me_value_bool(true), me_value_int(2))),
              "type error");
  TEST_SUCCESS();
}
TEST("integer division and remainder", "value/arithmetic/euclidean") {
  int64_t a[] = {7, -7, 7, -7};
  int64_t b[] = {3, 3, -3, -3};
  int64_t q[] = {2, -3, -2, 3};
  int64_t r[] = {1, 2, 1, 2};
  for(int i = 0; i < 4; ++i) {
    me_value_t x = me_value_int(a[i]), y = me_value_int(b[i]);
    TEST_ASSERT(me_value_idiv(x, y).as.i == q[i], "integer quotient");
    TEST_ASSERT(me_value_mod(x, y).as.i == r[i], "integer remainder");
    TEST_ASSERT(me_value_idiv(me_value_float((double)a[i]), y).as.i == q[i], "mixed quotient");
    TEST_ASSERT(me_value_mod(me_value_float((double)a[i]), y).as.f == (double)r[i],
                "mixed remainder");
  }
  TEST_ASSERT(me_value_idiv(me_value_int(INT64_MIN), me_value_int(-1)).as.i == INT64_MIN,
              "quotient wrap");
  TEST_ASSERT(me_value_mod(me_value_int(INT64_MIN), me_value_int(-1)).as.i == 0,
              "remainder overflow");
  me_value_t v = me_value_idiv(me_value_int(1), me_value_int(0));
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 1, "zero divisor");
  v = me_value_mod(me_value_int(1), me_value_int(0));
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 1, "integer remainder zero divisor");
  TEST_ASSERT(isnan(me_value_mod(me_value_float(1), me_value_int(0)).as.f),
              "float remainder zero divisor");
  v = me_value_idiv(me_value_float(INFINITY), me_value_int(1));
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 2, "non-finite operand");
  v = me_value_idiv(me_value_float(0x1p63), me_value_int(1));
  TEST_ASSERT(me_value_is_no_value(v) && v.as.i == 3, "quotient out of range");
  TEST_SUCCESS();
}
TEST("comparisons", "value/comparison") {
  me_value_t nil = me_value_nil(), one = me_value_int(1), nan = me_value_float(NAN);
  TEST_ASSERT(me_value_eq(nil, nil) && me_value_lt(nil, one), "nil ordering");
  TEST_ASSERT(me_value_lt(me_value_bool(false), me_value_bool(true)), "boolean ordering");
  TEST_ASSERT(!me_value_eq(me_value_bool(true), one), "boolean and number differ");
  TEST_ASSERT(me_value_eq(one, me_value_float(1.0)), "mixed numeric equality");
  TEST_ASSERT(me_value_lt(me_value_int(INT64_MAX), me_value_float(0x1p63)),
              "mixed precision boundary");
  TEST_ASSERT(me_value_gt(me_value_int(INT64_MIN), me_value_float(-INFINITY)), "negative infinity");
  TEST_ASSERT(!me_value_eq(nan, nan) && !me_value_lt(nan, one) && !me_value_ge(nan, one),
              "NaN unordered");
  TEST_ASSERT(me_value_ne(nan, nan), "NaN inequality");
  TEST_ASSERT(!me_value_eq(me_value_no_value(), me_value_no_value()), "no-value unordered");
  TEST_ASSERT(me_value_le(one, one) && me_value_ge(one, one), "inclusive comparisons");
  TEST_SUCCESS();
}
TEST("type names", "value/stringify/type") {
  TEST_ASSERT(!strcmp(me_value_type_stringify(ME_VALUE_TYPE_NIL), "nil"), "nil name");
  TEST_ASSERT(!strcmp(me_value_type_stringify(ME_VALUE_TYPE_BOOL), "bool"), "bool name");
  TEST_ASSERT(!strcmp(me_value_type_stringify(ME_VALUE_TYPE_INT), "int"), "int name");
  TEST_ASSERT(!strcmp(me_value_type_stringify(ME_VALUE_TYPE_FLOAT), "float"), "float name");
  TEST_ASSERT(!strcmp(me_value_type_stringify(ME_VALUE_TYPE_NO_VALUE), "no value"),
              "no-value name");
  TEST_ASSERT(!strcmp(me_value_type_stringify((me_value_type_t)99), "unknown"), "unknown name");
  TEST_SUCCESS();
}
