#include <float.h>
#include <math.h>
#include <metaunits/metaunits.h>
#include <string.h>

#include "metaunits_data.inc"

#define MU_COUNT(array) (sizeof(array) / sizeof((array)[0]))

const char* mu_configuration_id(void) { return mu_catalog_id; }

const mu_unit* mu_get_unit(mu_unit_type type) { return type < MU_COUNT(mu_units_table) ? &mu_units_table[type] : NULL; }

const mu_quantity* mu_get_quantity(mu_quantity_type type) {
  return type < MU_COUNT(mu_quantities_table) ? &mu_quantities_table[type] : NULL;
}

const mu_unit* mu_find_unit(const char* identifier) {
  if (!identifier) {
    return NULL;
  }
  size_t first = 0;
  size_t last = MU_COUNT(mu_units_by_identifier);
  while (first < last) {
    const size_t middle = first + (last - first) / 2;
    const mu_unit* unit = &mu_units_table[mu_units_by_identifier[middle]];
    const int order = strcmp(identifier, unit->identifier);
    if (order == 0) {
      return unit;
    }
    if (order < 0) {
      last = middle;
    } else {
      first = middle + 1;
    }
  }
  return NULL;
}

const mu_quantity* mu_find_quantity(const char* identifier) {
  if (!identifier) {
    return NULL;
  }
  size_t first = 0;
  size_t last = MU_COUNT(mu_quantities_by_identifier);
  while (first < last) {
    const size_t middle = first + (last - first) / 2;
    const mu_quantity* quantity = &mu_quantities_table[mu_quantities_by_identifier[middle]];
    const int order = strcmp(identifier, quantity->identifier);
    if (order == 0) {
      return quantity;
    }
    if (order < 0) {
      last = middle;
    } else {
      first = middle + 1;
    }
  }
  return NULL;
}

mu_unit_span mu_get_units(void) {
  const mu_unit_span span = {mu_units_table, MU_COUNT(mu_units_table)};
  return span;
}

mu_quantity_span mu_get_quantities(void) {
  const mu_quantity_span span = {mu_quantities_table, MU_COUNT(mu_quantities_table)};
  return span;
}

mu_unit_span mu_get_compatible_units(mu_quantity_type quantity) {
  const mu_quantity* record = mu_get_quantity(quantity);
  const mu_unit_span empty = {NULL, 0};
  return record ? record->units : empty;
}

int32_t mu_is_compatible(mu_unit_type from, mu_unit_type to) {
  const mu_unit* source = mu_get_unit(from);
  const mu_unit* target = mu_get_unit(to);
  return source && target && source->quantity == target->quantity;
}

static double mu_tan_from_radians(double angle) {
  const double pi = 3.14159265358979323846;
  const double normalized = remainder(angle, pi);
  // Allow one rounding step at pi/2 without swallowing steep finite slopes.
  if (fabs(fabs(normalized) - pi / 2.0) <= DBL_EPSILON) {
    return copysign((double)INFINITY, normalized);
  }
  return tan(angle);
}
static double mu_to_si(const mu_unit* unit, double value) {
  switch (unit->transform) {
    case MU_TRANSFORM_LINEAR:
      return value * unit->scale;
    case MU_TRANSFORM_AFFINE:
      return value * unit->scale + unit->offset;
    case MU_TRANSFORM_ATAN:
      return atan(value * unit->scale);
    case MU_TRANSFORM_EXP10:
      return pow(10.0, value * unit->scale + unit->offset);
  }
  return (double)NAN;
}

static double mu_from_si(const mu_unit* unit, double si) {
  switch (unit->transform) {
    case MU_TRANSFORM_LINEAR:
      return si / unit->scale;
    case MU_TRANSFORM_AFFINE:
      return (si - unit->offset) / unit->scale;
    case MU_TRANSFORM_ATAN:
      return mu_tan_from_radians(si) / unit->scale;
    case MU_TRANSFORM_EXP10:
      return (log10(si) - unit->offset) / unit->scale;
  }
  return (double)NAN;
}

double mu_convert(mu_unit_type from, mu_unit_type to, double value) {
  if (!mu_is_compatible(from, to)) {
    return (double)NAN;
  }
  if (from == to) {
    return value;
  }
  return mu_from_si(&mu_units_table[to], mu_to_si(&mu_units_table[from], value));
}
