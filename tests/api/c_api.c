#include <math.h>
#include <metaunits/metaunits.h>
#include <string.h>

#include "check.h"

int main(void) {
  const mu_unit* kpa = mu_get_unit(MU_UNIT_kPa);
  CHECK(kpa && strcmp(kpa->symbol, "kPa") == 0);
  CHECK(mu_convert(MU_UNIT_kPa, MU_UNIT_Pa, 1.0) == 1000.0);

  const mu_unit_span group = mu_get_compatible_units(kpa->quantity);
  CHECK(group.size > 0);
  for (size_t i = 0; i < group.size; ++i) {
    CHECK(group.data[i].quantity == MU_QUANTITY_Pressure);
  }

  const mu_unit_type bad = (mu_unit_type)mu_get_units().size;
  CHECK(mu_get_unit(bad) == NULL);
  CHECK(mu_get_unit(UINT32_MAX) == NULL);
  CHECK(mu_get_quantity(UINT32_MAX) == NULL);
  CHECK(mu_get_compatible_units(UINT32_MAX).data == NULL);
  CHECK(mu_get_compatible_units(UINT32_MAX).size == 0);
  CHECK(mu_is_compatible(bad, bad) == 0);
  CHECK(mu_is_compatible(MU_UNIT_Pa, bad) == 0);
  CHECK(isnan(mu_convert(bad, bad, 1.0)));
  CHECK(isnan(mu_convert(MU_UNIT_Pa, MU_UNIT_m, 1.0)));

  const mu_unit_span units = mu_get_units();
  for (size_t i = 0; i < units.size; ++i) {
    CHECK(mu_find_unit(units.data[i].identifier) == mu_get_unit((mu_unit_type)i));
  }
  const mu_quantity_span quantities = mu_get_quantities();
  for (size_t i = 0; i < quantities.size; ++i) {
    CHECK(mu_find_quantity(quantities.data[i].identifier) == mu_get_quantity((mu_quantity_type)i));
  }
  CHECK(mu_find_unit("kPa") == kpa);
  CHECK(mu_find_unit(NULL) == NULL);
  CHECK(mu_find_quantity("") == NULL);
  return 0;
}
