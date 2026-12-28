#include <metaunits/metaunits.h>

#include "check.h"

int main(void) {
  CHECK(mu_find_unit("m") == mu_get_unit(MU_UNIT_m));
  CHECK(mu_find_quantity("Length") == mu_get_quantity(MU_QUANTITY_Length));
  CHECK(mu_find_unit("a") == NULL);
  CHECK(mu_find_unit("z") == NULL);
  CHECK(mu_find_unit("") == NULL);
  CHECK(mu_find_quantity("A") == NULL);
  CHECK(mu_find_quantity("Z") == NULL);
  return 0;
}
