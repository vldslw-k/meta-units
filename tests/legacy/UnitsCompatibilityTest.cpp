#include <gtest/gtest.h>

#include <algorithm>
#include <initializer_list>
#include <metaunits/metaunits.hpp>
#include <span>
#include <string_view>

namespace metaunits {
namespace {

void expectUnits(std::span<const Unit> units, std::initializer_list<std::string_view> symbols) {
  for (const auto expected : symbols) {
    EXPECT_TRUE(std::ranges::any_of(units, [&](const Unit& u) { return symbol(u) == expected; })) << expected;
  }
}

// Lookup by bare dimension was removed; the quantity carries the dimension.
TEST(UnitsCompatibilityTest, GetCompatibleUnits_ByDimension_Energy) {
  const auto& energy = get(QuantityType::Energy);
  const auto& d = energy.dimension.named;
  EXPECT_TRUE(d.m == 2 && d.kg == 1 && d.s == -2);
  expectUnits(getCompatibleUnits(QuantityType::Energy), {"J", "kJ", "BTU"});
}

TEST(UnitsCompatibilityTest, GetCompatibleUnits_ByUnit_MassFlowRate) {
  expectUnits(getCompatibleUnits(get(UnitType::kg_per_h)), {"kg/s", "kg/h", "g/s", "g/h"});
}

TEST(UnitsCompatibilityTest, GetCompatibleUnits_Length) { expectUnits(getCompatibleUnits(get(UnitType::m)), {"m", "km"}); }

TEST(UnitsCompatibilityTest, GetCompatibleUnits_Pressure) {
  expectUnits(getCompatibleUnits(get(UnitType::Pa)), {"Pa", "kPa", "bar", "atm", "psi"});
}

TEST(UnitsCompatibilityTest, GetCompatibleUnits_Temperature) { expectUnits(getCompatibleUnits(get(UnitType::K)), {"K", "°C", "°F"}); }

TEST(UnitsCompatibilityTest, GetCompatibleUnits_Fractions) { expectUnits(getCompatibleUnits(get(UnitType::percent)), {"%", "fraction"}); }

TEST(UnitsCompatibilityTest, GetCompatibleUnits_Power) { expectUnits(getCompatibleUnits(get(UnitType::W)), {"W", "kW"}); }

TEST(UnitsCompatibilityTest, GetCompatibleUnits_SpecificEnthalpy) {
  expectUnits(getCompatibleUnits(get(UnitType::kJ_per_kg)), {"kJ/kg", "kJ/g", "J/kg", "J/g"});
}

TEST(UnitsCompatibilityTest, GetCompatibleUnits_VolumeFlowRateAndDensity) {
  expectUnits(getCompatibleUnits(get(UnitType::m3_per_s)), {"m3/s", "m3/h"});
  expectUnits(getCompatibleUnits(get(UnitType::kg_per_m3)), {"kg/m3", "g/m3"});
}

TEST(UnitsCompatibilityTest, GetCompatibleUnits_ByPredefinedDimension_Energy) {
  expectUnits(getCompatibleUnits(QuantityType::Energy), {"J", "kJ", "BTU"});
}

TEST(UnitsCompatibilityTest, GetCompatibleUnits_ByPredefinedDimension_Temperature) {
  expectUnits(getCompatibleUnits(QuantityType::Temperature), {"K", "°C", "°F"});
}

}  // namespace
}  // namespace metaunits
