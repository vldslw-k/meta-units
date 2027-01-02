#include <metaunits/metaunits.h>
#include <string.h>

#include "check.h"

int main(void) {
  CHECK(mu_get_quantities().size == 1);
  CHECK(mu_get_units().size == 1);
  const mu_unit* odd = mu_get_unit(MU_UNIT_odd);
  CHECK(strcmp(odd->symbol, "q\"b\\s;[x?\?=@VALUE@\\u0000${value}\t\n\x01|\xC2\xB0") == 0);
  CHECK(odd->scale == 6894.757293168361);
  CHECK(odd->offset == -1.2345678901234567e-300);
  return 0;
}
