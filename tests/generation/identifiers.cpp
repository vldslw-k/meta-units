#include <metaunits/metaunits.hpp>

#include "check.h"

int main() {
  using namespace metaunits;

  for (const Unit& unit : getUnits()) {
    const auto type = static_cast<UnitType>(unit.type);
    CHECK(identifier(type) == identifier(unit));
    CHECK(findUnit(identifier(unit).data()) == type);
  }
  for (const Quantity& quantity : getQuantities()) {
    const auto type = static_cast<QuantityType>(quantity.type);
    CHECK(identifier(type) == identifier(quantity));
    CHECK(findQuantity(identifier(quantity).data()) == type);
  }

  CHECK(identifier(UnitType::Pa) == "Pa");
  CHECK(identifier(UnitType::Pa2) == "Pa2");
  CHECK(identifier(UnitType::Pa10) == "Pa10");
  CHECK(identifier(UnitType::Density) == "Density");
  CHECK(identifier(QuantityType::Density) == "Density");
  CHECK(!findUnit(nullptr));
  CHECK(!findUnit(""));
  CHECK(!findUnit("PA"));
  CHECK(!findQuantity(nullptr));
  CHECK(!findQuantity("density"));
  return 0;
}
