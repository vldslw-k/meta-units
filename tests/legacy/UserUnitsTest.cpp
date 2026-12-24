// Former runtime-registration scenarios; the units come from data/legacy_extra.json.
#include <gtest/gtest.h>

#include <algorithm>
#include <metaunits/metaunits.hpp>

namespace metaunits {
namespace {

TEST(UnitConverterTest, ConvertAngle_CustomAngleUnitsAreTreatedAsCoefficients) {
  EXPECT_NEAR(UnitConverter::convert(UnitType::slopeA, UnitType::slopeB, 1000.0), 1.0, 1e-12);
}

TEST(UnitBuilderTest, BuildSimpleUnit) {
  EXPECT_EQ(symbol(UnitType::m), "m");
  EXPECT_DOUBLE_EQ(get(UnitType::m).scale, 1.0);
}

TEST(UnitBuilderTest, BuildCompoundUnit) {
  EXPECT_EQ(symbol(UnitType::m_per_s2), "m/s2");
  EXPECT_DOUBLE_EQ(get(UnitType::m_per_s2).scale, 1.0);
}

TEST(UnitBuilderTest, BuildUnitWithPrefix) {
  EXPECT_EQ(symbol(UnitType::kg), "kg");
  EXPECT_DOUBLE_EQ(get(UnitType::kg).scale, 1.0);
}

TEST(UnitBuilderTest, BuildIncompatibleUnit) {
  EXPECT_EQ(symbol(UnitType::km_per_ms), "m/s");
  EXPECT_DOUBLE_EQ(get(UnitType::km_per_ms).scale, 1e6);
}

TEST(UnitBuilderTest, BuildAndConvertUnit) {
  EXPECT_DOUBLE_EQ(UnitConverter::convert(UnitType::kg_per_m3_user, UnitType::kg_per_m3, 1000.0), 1000.0);
  EXPECT_DOUBLE_EQ(UnitConverter::convert(UnitType::g_per_m3_user, UnitType::kg_per_m3, 1000.0), 1.0);
}

TEST(UserUnitsTest, RegisteredLengthUnitParticipatesInCompatibilitySearch) {
  const auto units = getCompatibleUnits(get(UnitType::m));
  EXPECT_TRUE(std::ranges::any_of(units, [](const Unit& u) { return symbol(u) == "cm_runtime"; }));
}

TEST(UserUnitsTest, RegisterWithPredefinedSymbolOverwritesOnlyUserRegistryEntry) {
  const auto units = getCompatibleUnits(QuantityType::Length);
  EXPECT_EQ(std::ranges::count_if(units, [](const Unit& u) { return symbol(u) == "km"; }), 2);
  EXPECT_NE(&get(UnitType::km), &get(UnitType::km_user));
}

}  // namespace
}  // namespace metaunits
