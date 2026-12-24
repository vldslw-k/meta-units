#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <metaunits/metaunits.hpp>
#include <numbers>

namespace metaunits {
namespace {

double convert(UnitType from, UnitType to, double value) { return UnitConverter::convert(get(from), get(to), value); }

constexpr double inf = std::numeric_limits<double>::infinity();

TEST(UnitConverterTest, ConvertSameUnit) { EXPECT_DOUBLE_EQ(convert(UnitType::m, UnitType::m, 100.0), 100.0); }

TEST(UnitConverterTest, ConvertCompatibleUnits) {
  EXPECT_DOUBLE_EQ(convert(UnitType::km, UnitType::m, 1.0), 1000.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::g, UnitType::kg, 1.0), 0.001);
}

TEST(UnitConverterTest, ConvertIncompatibleUnits) { EXPECT_TRUE(std::isnan(convert(UnitType::m, UnitType::kg, 1.0))); }

TEST(UnitConverterTest, ConvertLength) {
  EXPECT_DOUBLE_EQ(convert(UnitType::m, UnitType::km, 100.0), 0.1);
  EXPECT_DOUBLE_EQ(convert(UnitType::km, UnitType::m, 33.0), 33000.0);
}

TEST(UnitConverterTest, ConvertMass) {
  EXPECT_DOUBLE_EQ(convert(UnitType::kg, UnitType::g, 100.0), 100000.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::g, UnitType::kg, 33.0), 0.033);
}

TEST(UnitConverterTest, ConvertEnergy) {
  EXPECT_DOUBLE_EQ(convert(UnitType::kJ, UnitType::J, 1.0), 1000.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::Cal, UnitType::J, 1000.0), 4184.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::kCal, UnitType::J, 1.0), 4184.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::Wh, UnitType::J, 1000.0), 3.6e6);
  EXPECT_DOUBLE_EQ(convert(UnitType::kWh, UnitType::J, 1.0), 3.6e6);
  EXPECT_NEAR(convert(UnitType::BTU, UnitType::J, 1.0), 1055.0558, 1e-3);
}

TEST(UnitConverterTest, ConvertPower) {
  EXPECT_NEAR(convert(UnitType::kW, UnitType::W, 1.0), 1000.0, 1e-3);
  EXPECT_NEAR(convert(UnitType::kJ_per_h, UnitType::W, 1.0), 1 / 3.6, 1e-3);
  EXPECT_NEAR(convert(UnitType::BTU_per_h, UnitType::W, 1.0), 0.2931, 1e-3);
  EXPECT_NEAR(convert(UnitType::BTU_per_s, UnitType::W, 1.0), 1055.0558, 1e-3);
}

TEST(UnitConverterTest, ConvertPressure) {
  EXPECT_DOUBLE_EQ(convert(UnitType::atm, UnitType::Pa, 1.0), 101325.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::kPa, UnitType::Pa, 1.0), 1000.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::hPa, UnitType::Pa, 1.0), 100.0);
  EXPECT_DOUBLE_EQ(convert(UnitType::bar, UnitType::Pa, 1.0), 1e5);
  EXPECT_DOUBLE_EQ(convert(UnitType::psi, UnitType::Pa, 1.0), 6894.757293168361);
}

TEST(UnitConverterTest, ConvertTemperature) {
  EXPECT_DOUBLE_EQ(convert(UnitType::C, UnitType::K, 0.0), 273.15);
  EXPECT_DOUBLE_EQ(convert(UnitType::C, UnitType::K, 100.0), 373.15);
  EXPECT_DOUBLE_EQ(convert(UnitType::F, UnitType::C, 32.0), 0.0);
}

TEST(UnitConverterTest, ConvertTemperatureEdgeCases) {
  EXPECT_NEAR(convert(UnitType::C, UnitType::K, -273.15), 0.0, 1e-3);
  EXPECT_NEAR(convert(UnitType::F, UnitType::K, -459.67), 0.0, 1e-3);
}

TEST(UnitConverterTest, ConvertAngle_DegreeToRad) { EXPECT_NEAR(convert(UnitType::degree, UnitType::rad, 180.0), std::numbers::pi, 1e-12); }

TEST(UnitConverterTest, ConvertAngle_RadToDegree) { EXPECT_NEAR(convert(UnitType::rad, UnitType::degree, std::numbers::pi), 180.0, 1e-12); }

TEST(UnitConverterTest, ConvertAngle_DegreeToCoefficient) {
  EXPECT_NEAR(convert(UnitType::degree, UnitType::angle_coef, 45.0), 1.0, 1e-12);
}

TEST(UnitConverterTest, ConvertAngle_CoefficientToDegree) {
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::degree, 1.0), 45.0, 1e-12);
}

// Formerly used a runtime coefficient unit; only angle_coef is a slope now.
TEST(UnitConverterTest, ConvertAngle_DegreeToCustomCoefficientAndBack) {
  const double slope = convert(UnitType::degree, UnitType::angle_coef, 45.0);
  EXPECT_NEAR(slope, 1.0, 1e-9);
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::degree, slope), 45.0, 1e-9);
}

TEST(UnitConverterTest, ConvertAngle_RadToCustomCoefficientAndBack) {
  const double slope = convert(UnitType::rad, UnitType::angle_coef, std::numbers::pi / 4.0);
  EXPECT_NEAR(slope, 1.0, 1e-12);
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::rad, slope), std::numbers::pi / 4.0, 1e-12);
}

TEST(UnitConverterTest, ConvertAngle_Degree90ToCoefficientReturnsPositiveInfinity) {
  EXPECT_EQ(convert(UnitType::degree, UnitType::angle_coef, 90.0), inf);
}

TEST(UnitConverterTest, ConvertAngle_DegreeMinus90ToCoefficientReturnsNegativeInfinity) {
  EXPECT_EQ(convert(UnitType::degree, UnitType::angle_coef, -90.0), -inf);
}

TEST(UnitConverterTest, ConvertAngle_PositiveInfinityCoefficientToDegreeReturns90) {
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::degree, inf), 90.0, 1e-12);
}

TEST(UnitConverterTest, ConvertAngle_NegativeInfinityCoefficientToDegreeReturnsMinus90) {
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::degree, -inf), -90.0, 1e-12);
}

TEST(UnitConverterTest, ConvertAngle_PositiveInfinityCoefficientToRadReturnsHalfPi) {
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::rad, inf), std::numbers::pi / 2.0, 1e-12);
}

TEST(UnitConverterTest, ConvertAngle_NegativeInfinityCoefficientToRadReturnsMinusHalfPi) {
  EXPECT_NEAR(convert(UnitType::angle_coef, UnitType::rad, -inf), -std::numbers::pi / 2.0, 1e-12);
}

TEST(UnitConverterTest, ConvertFractions) { EXPECT_DOUBLE_EQ(convert(UnitType::percent, UnitType::fraction, 50.0), 0.5); }

TEST(UnitConverterTest, ConvertMassFlowRate) { EXPECT_DOUBLE_EQ(convert(UnitType::kg_per_h, UnitType::kg_per_s, 3600.0), 1.0); }

TEST(UnitConverterTest, ConvertVolumeFlowRate) { EXPECT_DOUBLE_EQ(convert(UnitType::m3_per_h, UnitType::m3_per_s, 3600.0), 1.0); }

TEST(UnitConverterTest, ConvertSpecificEnthalpy) { EXPECT_NEAR(convert(UnitType::kJ_per_kg, UnitType::kJ_per_g, 1000.0), 1.0, 1e-3); }

}  // namespace
}  // namespace metaunits
