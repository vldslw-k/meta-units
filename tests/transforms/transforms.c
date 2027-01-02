#include <math.h>
#include <metaunits/metaunits.h>

#include "check.h"

int main(void) {
  const double pi = 3.14159265358979323846;
  const mu_unit_type types[] = {MU_UNIT_mm,       MU_UNIT_affine,         MU_UNIT_slope_percent, MU_UNIT_dBm,
                                MU_UNIT_negative, MU_UNIT_negative_slope, MU_UNIT_inverse_log};
  CHECK(mu_get_quantities().size == 1);
  CHECK(mu_get_units().size == 13);
  CHECK(mu_get_unit(MU_UNIT_base)->transform == MU_TRANSFORM_LINEAR);
  CHECK(mu_get_unit(MU_UNIT_angle_coef)->transform == MU_TRANSFORM_LINEAR);
  CHECK(mu_get_unit(MU_UNIT_affine)->transform == MU_TRANSFORM_AFFINE);
  CHECK(mu_get_unit(MU_UNIT_slope)->transform == MU_TRANSFORM_ATAN);
  CHECK(mu_get_unit(MU_UNIT_dBm)->transform == MU_TRANSFORM_EXP10);
  CHECK(mu_get_unit(MU_UNIT_tiny)->scale == 1e-300);
  CHECK(mu_get_unit(MU_UNIT_subnormal)->scale == 1e-320);
  CHECK(mu_get_unit(MU_UNIT_maximum)->scale == 1.7976931348623157e308);
  CHECK_NEAR(mu_convert(MU_UNIT_mm, MU_UNIT_base, 1000), 1);
  CHECK_NEAR(mu_convert(MU_UNIT_base, MU_UNIT_mm, 1), 1000);
  CHECK_NEAR(mu_convert(MU_UNIT_angle_coef, MU_UNIT_base, 1), 2);
  CHECK_NEAR(mu_convert(MU_UNIT_slope, MU_UNIT_base, 1), pi / 4);
  CHECK_NEAR(mu_convert(MU_UNIT_slope, MU_UNIT_base, -1), -pi / 4);
  CHECK_NEAR(mu_convert(MU_UNIT_slope_percent, MU_UNIT_base, 100), pi / 4);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_slope, pi / 2) == INFINITY);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_slope, -pi / 2) == -INFINITY);
  CHECK(isinf(mu_convert(MU_UNIT_base, MU_UNIT_slope, 3 * pi / 2)));
  const double below = nextafter(pi / 2, 0.0);
  const double above = nextafter(pi / 2, pi);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_slope, below) == INFINITY);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_slope, above) == -INFINITY);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_slope, -below) == -INFINITY);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_slope, -above) == INFINITY);
  const double left = mu_convert(MU_UNIT_base, MU_UNIT_slope, nextafter(below, 0.0));
  const double right = mu_convert(MU_UNIT_base, MU_UNIT_slope, nextafter(above, pi));
  CHECK(isfinite(left) && left > 0);
  CHECK(isfinite(right) && right < 0);
  const double steep = mu_convert(MU_UNIT_slope, MU_UNIT_base, 1e12);
  CHECK(isfinite(mu_convert(MU_UNIT_base, MU_UNIT_slope, steep)));
  CHECK_NEAR(mu_convert(MU_UNIT_slope, MU_UNIT_base, INFINITY), pi / 2);
  CHECK_NEAR(mu_convert(MU_UNIT_slope, MU_UNIT_base, -INFINITY), -pi / 2);
  CHECK_NEAR(mu_convert(MU_UNIT_dBm, MU_UNIT_base, 0), 0.001);
  CHECK_NEAR(mu_convert(MU_UNIT_dBm, MU_UNIT_base, 30), 1);
  CHECK_NEAR(mu_convert(MU_UNIT_dBm, MU_UNIT_base, 60), 1000);
  CHECK_NEAR(mu_convert(MU_UNIT_base, MU_UNIT_dBm, 1), 30);
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_dBm, 0) == -INFINITY);
  CHECK(isnan(mu_convert(MU_UNIT_base, MU_UNIT_dBm, -1)));
  CHECK(mu_convert(MU_UNIT_base, MU_UNIT_dBm, INFINITY) == INFINITY);
  CHECK(isnan(mu_convert(MU_UNIT_base, MU_UNIT_dBm, NAN)));
  CHECK(isinf(mu_convert(MU_UNIT_dBm, MU_UNIT_base, 10000)));
  CHECK(mu_convert(MU_UNIT_dBm, MU_UNIT_base, -10000) == 0);
  for (size_t index = 0; index < sizeof(types) / sizeof(types[0]); ++index) {
    double si = mu_convert(types[index], MU_UNIT_base, 0.5);
    CHECK_NEAR(mu_convert(MU_UNIT_base, types[index], si), 0.5);
  }
  return 0;
}