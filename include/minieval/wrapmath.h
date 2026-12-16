#pragma once
#include <stdint.h>

static inline int64_t me_wrap_from_uint(uint64_t n) {
  if(n <= INT64_MAX) return (int64_t)n;
  return INT64_MIN + (int64_t)(n - (UINT64_C(1) << 63));
}
static inline int64_t me_wrap_add(int64_t a, int64_t b) {
  return me_wrap_from_uint((uint64_t)a + (uint64_t)b);
}
static inline int64_t me_wrap_sub(int64_t a, int64_t b) {
  return me_wrap_from_uint((uint64_t)a - (uint64_t)b);
}
static inline int64_t me_wrap_mul(int64_t a, int64_t b) {
  return me_wrap_from_uint((uint64_t)a * (uint64_t)b);
}
static inline int64_t me_wrap_neg(int64_t a) {
  return me_wrap_from_uint(0 - (uint64_t)a);
}
