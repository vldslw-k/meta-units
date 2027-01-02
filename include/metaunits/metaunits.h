/*
 * MetaUnits C11 API.
 *
 * Ownership: every returned pointer is borrowed from static read-only storage. It stays valid
 * until the library is unloaded and must not be freed. All functions are thread-safe.
 *
 * Errors: an unknown identifier yields NULL, an empty span, 0 or NaN, depending on the result type.
 * Conversion between different quantities yields NaN.
 *
 * Numeric IDs are local to one build configuration; persist the identifier strings instead.
 */
#ifndef METAUNITS_METAUNITS_H
#define METAUNITS_METAUNITS_H

#include <metaunits/types.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#define MU_STATIC_ASSERT(condition) static_assert(condition, #condition)
extern "C" {
#else
#define MU_STATIC_ASSERT(condition) _Static_assert(condition, #condition)
#endif

typedef uint32_t mu_unit_type;
typedef uint32_t mu_quantity_type;

#ifdef __cplusplus
enum mu_transform : uint32_t {
#else
typedef uint32_t mu_transform;
enum mu_transform_constants {
#endif
  MU_TRANSFORM_LINEAR = 0,
  MU_TRANSFORM_AFFINE = 1,
  MU_TRANSFORM_ATAN = 2,
  MU_TRANSFORM_EXP10 = 3
};

/* SI base exponents. */
typedef struct mu_dimension_named {
  int8_t m, kg, s, A, K, mol, cd;
} mu_dimension_named;

typedef union mu_dimension {
  int8_t exponents[7];
  mu_dimension_named named;
} mu_dimension;

MU_STATIC_ASSERT(sizeof(mu_dimension) == 7);
MU_STATIC_ASSERT(sizeof(mu_dimension_named) == 7);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, m) == 0);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, kg) == 1);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, s) == 2);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, A) == 3);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, K) == 4);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, mol) == 5);
MU_STATIC_ASSERT(offsetof(mu_dimension_named, cd) == 6);

typedef struct mu_unit {
  mu_unit_type type;
  mu_quantity_type quantity;
  double scale;
  double offset;
  const char* symbol; /* UTF-8, null-terminated, static lifetime */
  mu_transform transform;
  const char* identifier; /* enum name from the configuration, static lifetime */
} mu_unit;

typedef struct mu_unit_span {
  const mu_unit* data; /* NULL when size is 0 */
  size_t size;
} mu_unit_span;

typedef struct mu_quantity {
  mu_quantity_type type;
  mu_dimension dimension;
  mu_unit_span units;
  const char* identifier; /* enum name from the configuration, static lifetime */
} mu_quantity;

typedef struct mu_quantity_span {
  const mu_quantity* data;
  size_t size;
} mu_quantity_span;

/* Opaque catalog and ABI fingerprint, borrowed for the lifetime of the library. */
const char* mu_configuration_id(void);
const mu_unit* mu_get_unit(mu_unit_type type);
const mu_quantity* mu_get_quantity(mu_quantity_type type);
/* Exact, case-sensitive match; NULL for NULL or an unknown identifier. */
const mu_unit* mu_find_unit(const char* identifier);
const mu_quantity* mu_find_quantity(const char* identifier);
mu_unit_span mu_get_units(void);
mu_quantity_span mu_get_quantities(void);
mu_unit_span mu_get_compatible_units(mu_quantity_type quantity);
/* Returns 1 only for two known units of the same quantity. */
int32_t mu_is_compatible(mu_unit_type from, mu_unit_type to);
double mu_convert(mu_unit_type from, mu_unit_type to, double value);

#ifdef __cplusplus
}
#endif

#undef MU_STATIC_ASSERT

#endif
