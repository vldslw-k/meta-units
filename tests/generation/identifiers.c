#include <metaunits/metaunits.h>
#include <string.h>

#include "check.h"

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

int main(void) {
  /* type -> identifier -> record -> type for every record. */
  const mu_unit_span units = mu_get_units();
  for (size_t i = 0; i < units.size; ++i) {
    const mu_unit* unit = mu_get_unit(units.data[i].type);
    CHECK(mu_find_unit(unit->identifier) == unit);
  }
  const mu_quantity_span quantities = mu_get_quantities();
  for (size_t i = 0; i < quantities.size; ++i) {
    const mu_quantity* quantity = mu_get_quantity(quantities.data[i].type);
    CHECK(mu_find_quantity(quantity->identifier) == quantity);
  }

  /* Compatible units keep the declaration order. */
  static const char* const pressure[] = {"Pa_1", "pa", "Pa", "Pa2", "Pa10", "MPa", "kPa"};
  const mu_unit_span compatible = mu_get_compatible_units(MU_QUANTITY_Pressure);
  CHECK(compatible.size == COUNT(pressure));
  for (size_t i = 0; i < compatible.size; ++i) {
    CHECK(compatible.data[i].type == (mu_unit_type)i);
    CHECK(strcmp(compatible.data[i].identifier, pressure[i]) == 0);
  }

  /* First, middle and last keys of the sorted index. */
  CHECK(mu_find_unit("Density")->type == MU_UNIT_Density);
  CHECK(mu_find_unit("Pa2")->type == MU_UNIT_Pa2);
  CHECK(mu_find_unit("pa")->type == MU_UNIT_pa);
  CHECK(mu_find_quantity("Alpha")->type == MU_QUANTITY_Alpha);
  CHECK(mu_find_quantity("Density")->type == MU_QUANTITY_Density);
  CHECK(mu_find_quantity("Pressure")->type == MU_QUANTITY_Pressure);

  CHECK(mu_find_unit("Pa")->type == MU_UNIT_Pa);
  CHECK(mu_find_unit("Pa10")->type == MU_UNIT_Pa10);
  CHECK(mu_find_unit("Pa_1")->type == MU_UNIT_Pa_1);

  CHECK(strcmp(mu_get_unit(MU_UNIT_kg_per_m3)->identifier, "kg_per_m3") == 0);
  CHECK(strcmp(mu_get_unit(MU_UNIT_kg_per_m3)->symbol, "kg/m³") == 0);
  CHECK_NEAR(mu_convert(MU_UNIT_kPa, MU_UNIT_Pa, 1.0), 1000.0);

  /* Missing before, between and after the keys, and near misses. */
  static const char* const missing[] = {"",    "A",   "P",   "PA",     "Pa1",   "Pa20",        "Pa_",
                                        " Pa", "Pa ", "zzz", "kg/m³", "Pa.1", "MU_UNIT_Pa", "0"};
  for (size_t i = 0; i < COUNT(missing); ++i) {
    CHECK(mu_find_unit(missing[i]) == NULL);
    CHECK(mu_find_quantity(missing[i]) == NULL);
  }
  CHECK(mu_find_unit(NULL) == NULL);
  CHECK(mu_find_quantity(NULL) == NULL);

  /* Units and quantities have separate namespaces. */
  CHECK(mu_find_unit("Pressure") == NULL);
  CHECK(mu_find_quantity("Pa") == NULL);
  return 0;
}
