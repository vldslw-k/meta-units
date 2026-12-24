#include <math.h>
#include <metaunits/metaunits.h>

#include "check.h"

int main(void) {
  CHECK_NEAR(mu_convert(MU_UNIT_mm, MU_UNIT_m, 1000), 1);
  CHECK_NEAR(mu_convert(MU_UNIT_m, MU_UNIT_mm, 1), 1000);
  CHECK_NEAR(mu_convert(MU_UNIT_C, MU_UNIT_K, 0), 273.15);
  CHECK_NEAR(mu_convert(MU_UNIT_K, MU_UNIT_C, 273.15), 0);
  CHECK_NEAR(mu_convert(MU_UNIT_F, MU_UNIT_C, 32), 0);
  CHECK_NEAR(mu_convert(MU_UNIT_angle_coef, MU_UNIT_degree, 1), 45);
  CHECK_NEAR(mu_convert(MU_UNIT_angle_coef, MU_UNIT_degree, -1), -45);
  CHECK(mu_convert(MU_UNIT_degree, MU_UNIT_angle_coef, 90) == INFINITY);
  CHECK(mu_convert(MU_UNIT_degree, MU_UNIT_angle_coef, -90) == -INFINITY);
  CHECK_NEAR(mu_convert(MU_UNIT_slope_percent, MU_UNIT_degree, 100), 45);
  CHECK_NEAR(mu_convert(MU_UNIT_dBm, MU_UNIT_W, 0), 0.001);
  CHECK_NEAR(mu_convert(MU_UNIT_dBm, MU_UNIT_W, 30), 1);
  CHECK_NEAR(mu_convert(MU_UNIT_dBm, MU_UNIT_W, 60), 1000);
  CHECK_NEAR(mu_convert(MU_UNIT_W, MU_UNIT_dBm, 1), 30);
  return 0;
}