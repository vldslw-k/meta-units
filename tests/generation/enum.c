#include <metaunits/metaunits.h>

_Static_assert(MU_QUANTITY_Pressure == 0, "Pressure");
_Static_assert(MU_QUANTITY_Temperature == 1, "Temperature");
_Static_assert(MU_QUANTITY_TemperatureDifference == 2, "TemperatureDifference");
_Static_assert(MU_QUANTITY_GenericFraction == 3, "GenericFraction");

_Static_assert(MU_UNIT_Pa == 0, "Pa");
_Static_assert(MU_UNIT_kPa == 1, "kPa");
_Static_assert(MU_UNIT_C == 2, "C");
_Static_assert(MU_UNIT_K == 3, "K");
_Static_assert(MU_UNIT_delta_C == 4, "delta_C");
_Static_assert(MU_UNIT_percent == 5, "percent");

int main(void) { return mu_get_units().size == 6 && mu_get_quantities().size == 4 ? 0 : 1; }
