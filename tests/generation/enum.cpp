#include <metaunits/metaunits.hpp>

using metaunits::QuantityType;
using metaunits::UnitType;

static_assert(static_cast<int>(QuantityType::Pressure) == 0);
static_assert(static_cast<int>(QuantityType::Temperature) == 1);
static_assert(static_cast<int>(QuantityType::TemperatureDifference) == 2);
static_assert(static_cast<int>(QuantityType::GenericFraction) == 3);

static_assert(static_cast<int>(UnitType::Pa) == 0);
static_assert(static_cast<int>(UnitType::kPa) == 1);
static_assert(static_cast<int>(UnitType::C) == 2);
static_assert(static_cast<int>(UnitType::K) == 3);
static_assert(static_cast<int>(UnitType::delta_C) == 4);
static_assert(static_cast<int>(UnitType::percent) == 5);

int main() { return metaunits::getUnits().size() == 6 && metaunits::getQuantities().size() == 4 ? 0 : 1; }
