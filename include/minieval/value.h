#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum me_value_type_t {
  ME_VALUE_TYPE_NIL = 0,
  ME_VALUE_TYPE_BOOL = 1,
  ME_VALUE_TYPE_INT = 2,
  ME_VALUE_TYPE_FLOAT = 3,
  ME_VALUE_TYPE_NO_VALUE = 255,
  // no-value can be used as a container too nothing says you cannot do that
} me_value_type_t;
typedef struct me_value_t {
  me_value_type_t type;
  union {
    bool b;
    int64_t i;
    double f;
  } as;
} me_value_t;

// return whether the value is nil
static inline bool me_value_is_nil(me_value_t v) {
  return v.type == ME_VALUE_TYPE_NIL;
}
// return whether the value is a boolean
static inline bool me_value_is_bool(me_value_t v) {
  return v.type == ME_VALUE_TYPE_BOOL;
}
// return whether the value is an integer
static inline bool me_value_is_int(me_value_t v) {
  return v.type == ME_VALUE_TYPE_INT;
}
// return whether the value is a float
static inline bool me_value_is_float(me_value_t v) {
  return v.type == ME_VALUE_TYPE_FLOAT;
}
// return whether the value is a no-value
static inline bool me_value_is_no_value(me_value_t v) {
  return v.type == ME_VALUE_TYPE_NO_VALUE;
}
// return whether the value is an integer or float (numeric type)
static inline bool me_value_is_numeric(me_value_t v) {
  return v.type == ME_VALUE_TYPE_INT || v.type == ME_VALUE_TYPE_FLOAT;
}

// construct a nil value
static inline me_value_t me_value_nil(void) {
  return (me_value_t){.type = ME_VALUE_TYPE_NIL};
}
// construct a boolean value
static inline me_value_t me_value_bool(bool b) {
  return (me_value_t){.type = ME_VALUE_TYPE_BOOL, .as.b = b};
}
// construct an integer value
static inline me_value_t me_value_int(int64_t i) {
  return (me_value_t){.type = ME_VALUE_TYPE_INT, .as.i = i};
}
// construct a floating-point value
static inline me_value_t me_value_float(double f) {
  return (me_value_t){.type = ME_VALUE_TYPE_FLOAT, .as.f = f};
}
// construct a no-value with no payload
static inline me_value_t me_value_no_value(void) {
  return (me_value_t){.type = ME_VALUE_TYPE_NO_VALUE, .as.i = 0};
}
// construct a no-value with an integer payload
static inline me_value_t me_value_no_value_i_container(int64_t i) {
  return (me_value_t){.type = ME_VALUE_TYPE_NO_VALUE, .as.i = i};
}
// construct a no-value with a float payload
static inline me_value_t me_value_no_value_f_container(double f) {
  return (me_value_t){.type = ME_VALUE_TYPE_NO_VALUE, .as.f = f};
}
// construct a no-value with a boolean payload
static inline me_value_t me_value_no_value_b_container(bool b) {
  return (me_value_t){.type = ME_VALUE_TYPE_NO_VALUE, .as.b = b};
}

// convert nil or a scalar to a boolean
// - returns no-value for invalid types (type error)
static inline me_value_t me_value_to_bool(me_value_t v) {
  switch(v.type) {
    case ME_VALUE_TYPE_NIL: return me_value_bool(false);
    case ME_VALUE_TYPE_BOOL: return v;
    case ME_VALUE_TYPE_INT: return me_value_bool(v.as.i != 0);
    case ME_VALUE_TYPE_FLOAT: return me_value_bool(v.as.f != 0.0 && v.as.f == v.as.f);
    default: return me_value_no_value();
  }
}
// convert a boolean or number to an integer, truncating floats toward zero
//
// no-value indicates
// - .as.i == 0: type error
// - .as.i == 1: unrepresentable as int
static inline me_value_t me_value_to_int(me_value_t v) {
  switch(v.type) {
    case ME_VALUE_TYPE_BOOL: return me_value_int(v.as.b);
    case ME_VALUE_TYPE_INT: return v;
    case ME_VALUE_TYPE_FLOAT:
      if(!(v.as.f >= -0x1p63 && v.as.f < 0x1p63)) return me_value_no_value_i_container(1);
      return me_value_int((int64_t)v.as.f);
    default: return me_value_no_value_i_container(0);
  }
}
// convert a boolean or number to a float
// - returns no-value for invalid types (type error)
static inline me_value_t me_value_to_float(me_value_t v) {
  switch(v.type) {
    case ME_VALUE_TYPE_BOOL: return me_value_float(v.as.b);
    case ME_VALUE_TYPE_INT: return me_value_float((double)v.as.i);
    case ME_VALUE_TYPE_FLOAT: return v;
    default: return me_value_no_value();
  }
}

// add numeric values
//
// no-value indicates a type error
me_value_t me_value_add(me_value_t a, me_value_t b);
// subtract numeric values
//
// no-value indicates a type error
me_value_t me_value_sub(me_value_t a, me_value_t b);
// multiply numeric values
//
// no-value indicates a type error
me_value_t me_value_mul(me_value_t a, me_value_t b);
// divide numeric values
//
// no-value indicates a type error
me_value_t me_value_div(me_value_t a, me_value_t b);
// calculate integer quotient
//
// no-value indicates
// - .as.i == 0: type error
// - .as.i == 1: division by zero
// - .as.i == 2: non-finite integer-division operand
// - .as.i == 3: integer-division quotient out of range
me_value_t me_value_idiv(me_value_t a, me_value_t b);
// calculate remainder
//
// no-value indicates
// - .as.i == 0: type error
// - .as.i == 1: division by zero
me_value_t me_value_mod(me_value_t a, me_value_t b);
// negate a numeric value
//
// no-value indicates type error
me_value_t me_value_neg(me_value_t a);

// return whether a is less than b
bool me_value_lt(me_value_t a, me_value_t b);
// return whether a is greater than b
bool me_value_gt(me_value_t a, me_value_t b);
// return whether values are equal
bool me_value_eq(me_value_t a, me_value_t b);
// return whether a is less than or equal to b
static inline bool me_value_le(me_value_t a, me_value_t b) {
  return me_value_lt(a, b) || me_value_eq(a, b);
}
// return whether a is greater than or equal to b
static inline bool me_value_ge(me_value_t a, me_value_t b) {
  return me_value_gt(a, b) || me_value_eq(a, b);
}
// return whether values are unequal
static inline bool me_value_ne(me_value_t a, me_value_t b) {
  return !me_value_eq(a, b);
}
// return the logical negation of the value's truthiness
static inline bool me_value_not(me_value_t v) {
  return !me_value_to_bool(v).as.b;
}

// stringify the value type name
const char* me_value_type_stringify(me_value_type_t t);
// stringify the value
const char* me_value_stringify(me_value_t v);
