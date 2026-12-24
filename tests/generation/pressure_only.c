#include <metaunits/metaunits.h>

#include "check.h"

int main(void) {
  CHECK(mu_get_quantities().size == 1);
  CHECK(mu_get_units().size == 2);
  CHECK(mu_convert(MU_UNIT_kPa, MU_UNIT_Pa, 1.0) == 1000.0);
  return 0;
}
