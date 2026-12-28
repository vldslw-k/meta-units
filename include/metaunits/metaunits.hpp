#pragma once

#include <metaunits/metaunits.h>

#include <metaunits/types.hpp>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>

namespace metaunits {

using Unit = mu_unit;
using Quantity = mu_quantity;
using Dimension = mu_dimension;
using Transform = mu_transform;
using PredefinedUnits = UnitType;

// Records are static, so returned references and spans never dangle.
inline const Unit& get(UnitType type) {
  const Unit* unit = mu_get_unit(static_cast<mu_unit_type>(type));
  if (!unit) throw std::out_of_range("metaunits: unknown unit type");
  return *unit;
}

inline const Quantity& get(QuantityType type) {
  const Quantity* quantity = mu_get_quantity(static_cast<mu_quantity_type>(type));
  if (!quantity) throw std::out_of_range("metaunits: unknown quantity type");
  return *quantity;
}

inline std::span<const Unit> getUnits() noexcept {
  const auto span = mu_get_units();
  return {span.data, span.size};
}

inline std::span<const Quantity> getQuantities() noexcept {
  const auto span = mu_get_quantities();
  return {span.data, span.size};
}

inline std::span<const Unit> getCompatibleUnits(QuantityType quantity) noexcept {
  const auto span = mu_get_compatible_units(static_cast<mu_quantity_type>(quantity));
  return {span.data, span.size};
}

inline std::span<const Unit> getCompatibleUnits(const Unit& unit) noexcept {
  return getCompatibleUnits(static_cast<QuantityType>(unit.quantity));
}

inline bool isCompatible(UnitType from, UnitType to) noexcept {
  return mu_is_compatible(static_cast<mu_unit_type>(from), static_cast<mu_unit_type>(to)) != 0;
}

inline bool isCompatible(const Unit& from, const Unit& to) noexcept { return mu_is_compatible(from.type, to.type) != 0; }

inline std::string_view symbol(const Unit& unit) noexcept { return unit.symbol; }

inline std::string_view symbol(UnitType type) { return get(type).symbol; }

inline std::string_view identifier(const Unit& unit) noexcept { return unit.identifier; }

inline std::string_view identifier(const Quantity& quantity) noexcept { return quantity.identifier; }

inline std::string_view identifier(UnitType type) { return get(type).identifier; }

inline std::string_view identifier(QuantityType type) { return get(type).identifier; }

// const char* rather than string_view: the C lookup needs a null terminator.
inline std::optional<UnitType> findUnit(const char* name) noexcept {
  const Unit* unit = mu_find_unit(name);
  if (!unit) return std::nullopt;
  return static_cast<UnitType>(unit->type);
}

inline std::optional<QuantityType> findQuantity(const char* name) noexcept {
  const Quantity* quantity = mu_find_quantity(name);
  if (!quantity) return std::nullopt;
  return static_cast<QuantityType>(quantity->type);
}

class UnitConverter {
 public:
  static double convert(const Unit& from, const Unit& to, double value) noexcept { return mu_convert(from.type, to.type, value); }

  static double convert(UnitType from, UnitType to, double value) noexcept {
    return mu_convert(static_cast<mu_unit_type>(from), static_cast<mu_unit_type>(to), value);
  }
};

}  // namespace metaunits
