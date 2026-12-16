#include "minieval/value.h"
#include "minieval/wrapmath.h"
#include <math.h>
#include <stdint.h>

static inline double numeric_float(me_value_t v) {
  return me_value_to_float(v).as.f;
}
static int compare_int_float(int64_t i, double f) {
  if(isnan(f)) return 2;
  if(f >= 0x1p63) return -1;
  if(f < -0x1p63) return 1;
  int64_t n = (int64_t)f;
  if(i < n) return -1;
  if(i > n) return 1;
  double fraction = f - (double)n;
  return fraction > 0 ? -1 : fraction < 0 ? 1 : 0;
}
static int compare_values(me_value_t a, me_value_t b) {
  if(a.type == ME_VALUE_TYPE_NO_VALUE || b.type == ME_VALUE_TYPE_NO_VALUE) return 2;
  if(me_value_is_nil(a)) return me_value_is_nil(b) ? 0 : -1;
  if(me_value_is_nil(b)) return 1;
  if(me_value_is_bool(a) && me_value_is_bool(b)) return (int)a.as.b - (int)b.as.b;
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return 2;
  if(me_value_is_int(a) && me_value_is_int(b)) return (a.as.i > b.as.i) - (a.as.i < b.as.i);
  if(me_value_is_int(a)) return compare_int_float(a.as.i, b.as.f);
  if(me_value_is_int(b)) {
    int cmp = compare_int_float(b.as.i, a.as.f);
    return cmp == 2 ? 2 : -cmp;
  }
  if(isnan(a.as.f) || isnan(b.as.f)) return 2;
  return (a.as.f > b.as.f) - (a.as.f < b.as.f);
}

me_value_t me_value_add(me_value_t a, me_value_t b) {
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return me_value_no_value();
  if(me_value_is_int(a) && me_value_is_int(b)) return me_value_int(me_wrap_add(a.as.i, b.as.i));
  return me_value_float(numeric_float(a) + numeric_float(b));
}
me_value_t me_value_sub(me_value_t a, me_value_t b) {
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return me_value_no_value();
  if(me_value_is_int(a) && me_value_is_int(b)) return me_value_int(me_wrap_sub(a.as.i, b.as.i));
  return me_value_float(numeric_float(a) - numeric_float(b));
}
me_value_t me_value_mul(me_value_t a, me_value_t b) {
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return me_value_no_value();
  if(me_value_is_int(a) && me_value_is_int(b)) return me_value_int(me_wrap_mul(a.as.i, b.as.i));
  return me_value_float(numeric_float(a) * numeric_float(b));
}
me_value_t me_value_div(me_value_t a, me_value_t b) {
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return me_value_no_value();
  return me_value_float(numeric_float(a) / numeric_float(b));
}
me_value_t me_value_idiv(me_value_t a, me_value_t b) {
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return me_value_no_value();
  if(me_value_is_int(a) && me_value_is_int(b)) {
    if(!b.as.i) return me_value_no_value_i_container(1);
    if(a.as.i == INT64_MIN && b.as.i == -1) return me_value_int(INT64_MIN);
    int64_t q = a.as.i / b.as.i, r = a.as.i % b.as.i;
    if(r < 0) q -= b.as.i > 0 ? 1 : -1;
    return me_value_int(q);
  }
  double x = numeric_float(a), y = numeric_float(b);
  if(y == 0.0) return me_value_no_value_i_container(1);
  if(!isfinite(x) || !isfinite(y)) return me_value_no_value_i_container(2);
  if(x == 0.0) return me_value_int(0);
  int xe, ye;
  uint64_t xm = (uint64_t)ldexp(frexp(fabs(x), &xe), 53);
  uint64_t ym = (uint64_t)ldexp(frexp(fabs(y), &ye), 53);
  int shift = xe - ye;
  __uint128_t n = xm, d = ym, q, r;
  if(shift > 74) return me_value_no_value_i_container(3);
  if(shift < -74) {
    q = 0;
    r = 1;
  } else {
    if(shift >= 0) n <<= shift;
    else d <<= -shift;
    q = n / d;
    r = n % d;
  }
  bool negative = signbit(x) != signbit(y);
  if(signbit(x) && r) ++q;
  if(q > ((__uint128_t)1 << 63) || (!negative && q == ((__uint128_t)1 << 63)))
    return me_value_no_value_i_container(3);
  if(negative) return me_value_int(q == ((__uint128_t)1 << 63) ? INT64_MIN : -(int64_t)q);
  return me_value_int((int64_t)q);
}
me_value_t me_value_mod(me_value_t a, me_value_t b) {
  if(!me_value_is_numeric(a) || !me_value_is_numeric(b)) return me_value_no_value();
  if(me_value_is_int(a) && me_value_is_int(b)) {
    if(!b.as.i) return me_value_no_value_i_container(1);
    if(a.as.i == INT64_MIN && b.as.i == -1) return me_value_int(0);
    int64_t r = a.as.i % b.as.i;
    if(r < 0) return me_value_int(me_wrap_add(r, b.as.i < 0 ? me_wrap_neg(b.as.i) : b.as.i));
    return me_value_int(r);
  }
  double x = numeric_float(a), y = numeric_float(b);
  if(!isfinite(x) || !isfinite(y) || y == 0.0) return me_value_float(NAN);
  double r = fmod(x, y), divisor = fabs(y);
  if(r < 0.0) {
    r += divisor;
    if(r == divisor) r = nextafter(divisor, 0.0);
  }
  if(r == 0.0) r = 0.0;
  return me_value_float(r);
}
me_value_t me_value_neg(me_value_t a) {
  if(me_value_is_int(a)) return me_value_int(me_wrap_neg(a.as.i));
  if(me_value_is_float(a)) return me_value_float(-a.as.f);
  return me_value_no_value();
}

bool me_value_lt(me_value_t a, me_value_t b) {
  return compare_values(a, b) == -1;
}
bool me_value_gt(me_value_t a, me_value_t b) {
  return compare_values(a, b) == 1;
}
bool me_value_eq(me_value_t a, me_value_t b) {
  return compare_values(a, b) == 0;
}

const char* me_value_type_stringify(me_value_type_t t) {
  switch(t) {
    case ME_VALUE_TYPE_NIL: return "nil";
    case ME_VALUE_TYPE_BOOL: return "bool";
    case ME_VALUE_TYPE_INT: return "int";
    case ME_VALUE_TYPE_FLOAT: return "float";
    case ME_VALUE_TYPE_NO_VALUE: return "no value";
    default: return "unknown";
  }
}
// value stringification todo
