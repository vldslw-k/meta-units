#include <metaunits/metaunits.h>
#include <stdio.h>

int main(void) {
  printf("%.3f mmH2O\n", mu_convert(MU_UNIT_kPa, MU_UNIT_mmH2O, 1.0));
  return 0;
}
