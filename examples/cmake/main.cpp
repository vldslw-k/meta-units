#include <cstdio>
#include <metaunits/metaunits.hpp>

int main() {
  using namespace metaunits;
  std::printf("%.3f mmH2O\n", UnitConverter::convert(UnitType::kPa, UnitType::mmH2O, 1.0));
  for (const Unit& unit : getCompatibleUnits(QuantityType::Pressure)) std::printf("%s\n", unit.symbol);
}
