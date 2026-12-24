#include <metaunits/metaunits.h>

#include "check.h"

int main(void) {
#ifdef MU_TEST_REVERSED
  const mu_unit_type expected[] = {MU_UNIT_mmH2O, MU_UNIT_Pa, MU_UNIT_kPa};
#else
  const mu_unit_type expected[] = {MU_UNIT_Pa, MU_UNIT_kPa, MU_UNIT_mmH2O};
#endif
  const mu_unit_span group = mu_get_compatible_units(MU_QUANTITY_Pressure);
  CHECK(group.size == 3);
  for (size_t i = 0; i < group.size; ++i) {
    CHECK(group.data[i].type == expected[i]);
    CHECK(expected[i] == i);
  }
  CHECK_NEAR(mu_convert(MU_UNIT_mmH2O, MU_UNIT_Pa, 1.0), 9.80665);
  return 0;
}
