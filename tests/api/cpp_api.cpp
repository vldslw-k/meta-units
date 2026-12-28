#include <cmath>
#include <limits>
#include <metaunits/metaunits.hpp>
#include <numbers>
#include <vector>

#include "check.h"

using namespace metaunits;

static void documentedExample() {
  const auto& source = get(PredefinedUnits::kPa);
  const auto& target = get(UnitType::Pa);
  const double p = UnitConverter::convert(source, target, 1.0);
  CHECK(p == 1000.0);
  CHECK(p == UnitConverter::convert(UnitType::kPa, UnitType::Pa, 1.0));
  const double t = UnitConverter::convert(UnitType::C, UnitType::K, 20.0);
  CHECK_NEAR(t, 293.15);

  const auto& pressure = get(QuantityType::Pressure);
  for (const auto& u : getCompatibleUnits(QuantityType::Pressure)) {
    CHECK(!symbol(u).empty() && u.scale > 0.0);
  }

  CHECK(&source == mu_get_unit(MU_UNIT_kPa));
  CHECK(&pressure == mu_get_quantity(MU_QUANTITY_Pressure));
  CHECK(getCompatibleUnits(source).data() == pressure.units.data);
  CHECK(getUnits().data() == mu_get_units().data);
  CHECK(getQuantities().data() == mu_get_quantities().data);
}

static void completeness() {
  const auto units = getUnits();
  const auto quantities = getQuantities();

  std::vector<int> covered(units.size(), 0);
  for (std::size_t i = 0; i < quantities.size(); ++i) {
    const Quantity& q = quantities[i];
    CHECK(q.type == i);
    CHECK((q.units.size == 0) == (q.units.data == nullptr));
    for (const Unit& u : getCompatibleUnits(static_cast<QuantityType>(i))) {
      CHECK(u.quantity == q.type);
      ++covered[static_cast<std::size_t>(&u - units.data())];
    }
  }
  for (std::size_t i = 0; i < units.size(); ++i) {
    CHECK(units[i].type == i);
    CHECK(covered[i] == 1);
  }
  CHECK(getCompatibleUnits(QuantityType::UserDefined).empty());
}

static void dimensionsAndSemantics() {
  const auto& pressure = get(QuantityType::Pressure).dimension.named;
  CHECK(pressure.m == -1 && pressure.kg == 1 && pressure.s == -2);
  CHECK(pressure.A == 0 && pressure.K == 0 && pressure.mol == 0 && pressure.cd == 0);

  const auto& enthalpy = get(QuantityType::SpecificEnthalpy).dimension.named;
  CHECK(enthalpy.m == 2 && enthalpy.kg == 0 && enthalpy.s == -2);

  const auto& none = get(QuantityType::Dimensionless).dimension.named;
  CHECK(!none.m && !none.kg && !none.s && !none.A && !none.K && !none.mol && !none.cd);

  CHECK(!isCompatible(UnitType::C, UnitType::delta_C));
  CHECK(std::isnan(UnitConverter::convert(UnitType::C, UnitType::delta_C, 1.0)));
  CHECK_NEAR(UnitConverter::convert(UnitType::delta_F, UnitType::delta_K, 18.0), 10.0);
}

static void coefficients() {
  const Transform transform = get(UnitType::C).transform;
  CHECK(transform == MU_TRANSFORM_AFFINE);
  CHECK(get(UnitType::angle_coef).transform == MU_TRANSFORM_ATAN);
  CHECK(get(UnitType::m).transform == MU_TRANSFORM_LINEAR);
  CHECK(get(UnitType::psi).scale == 6894.757293168361);
  CHECK(get(UnitType::BTU).scale == 1055.05585262);
  CHECK(get(UnitType::F).scale == 5.0 / 9.0);
  CHECK(get(UnitType::F).offset == 255.3722222222222);
  CHECK(get(UnitType::degree).scale == std::numbers::pi / 180.0);
  CHECK(get(UnitType::kJ_per_h).scale == 1000.0 / 3600.0);
  CHECK(get(UnitType::BTU_per_h).scale == 1055.05585262 / 3600.0);
  CHECK(get(UnitType::kg_per_h).scale == 1.0 / 3600.0);
  CHECK(get(UnitType::g_per_h).scale == 1e-3 / 3600.0);
  CHECK(get(UnitType::kJ_per_g).scale == 1000.0 / 1e-3);
}

static void specialCases() {
  constexpr double inf = std::numeric_limits<double>::infinity();
  const auto toSlope = [](double degrees) { return UnitConverter::convert(UnitType::degree, UnitType::angle_coef, degrees); };
  CHECK(toSlope(90.0) == inf);
  CHECK(toSlope(-90.0) == -inf);
  CHECK_NEAR(UnitConverter::convert(UnitType::angle_coef, UnitType::degree, inf), 90.0);
  CHECK_NEAR(UnitConverter::convert(UnitType::angle_coef, UnitType::degree, -inf), -90.0);
  CHECK(UnitConverter::convert(UnitType::angle_coef, UnitType::angle_coef, 0.3) == 0.3);
  CHECK(UnitConverter::convert(UnitType::F, UnitType::F, 0.1) == 0.1);

  const auto bad = static_cast<UnitType>(getUnits().size());
  CHECK(!isCompatible(bad, bad));
  CHECK(std::isnan(UnitConverter::convert(bad, bad, 1.0)));
  CHECK(getCompatibleUnits(static_cast<QuantityType>(getQuantities().size())).empty());

  bool unitThrew = false;
  try {
    (void)get(bad);
  } catch (const std::out_of_range&) {
    unitThrew = true;
  }
  CHECK(unitThrew);

  bool quantityThrew = false;
  try {
    (void)get(static_cast<QuantityType>(getQuantities().size()));
  } catch (const std::out_of_range&) {
    quantityThrew = true;
  }
  CHECK(quantityThrew);
}

static void identifiers() {
  for (const Unit& u : getUnits()) {
    CHECK(findUnit(u.identifier) == static_cast<UnitType>(u.type));
  }
  for (const Quantity& q : getQuantities()) {
    CHECK(findQuantity(q.identifier) == static_cast<QuantityType>(q.type));
  }
  CHECK(identifier(UnitType::kPa) == "kPa");
  CHECK(identifier(QuantityType::Pressure) == "Pressure");
  CHECK(!findUnit("missing"));
}

int main() {
  identifiers();
  documentedExample();
  completeness();
  dimensionsAndSemantics();
  coefficients();
  specialCases();
  return 0;
}
