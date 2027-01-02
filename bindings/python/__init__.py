"""Python bindings for a single compiled MetaUnits catalog."""

import ctypes as _ct
import sys as _sys
from enum import IntEnum
from pathlib import Path
from typing import NamedTuple, Optional, Tuple

from ._enums import CONFIGURATION_ID, QuantityType, UnitType

__all__ = [
    "CONFIGURATION_ID", "QuantityType", "UnitType", "Transform", "Dimension",
    "Unit", "Quantity", "convert", "is_compatible", "get_unit", "get_quantity",
    "find_unit", "find_quantity", "get_units", "get_quantities", "get_compatible_units",
]


class Transform(IntEnum):
    Linear = 0
    Affine = 1
    Atan = 2
    Exp10 = 3


class Dimension(NamedTuple):
    m: int
    kg: int
    s: int
    A: int
    K: int
    mol: int
    cd: int


class Unit(NamedTuple):
    type: UnitType
    quantity: QuantityType
    scale: float
    offset: float
    symbol: str
    transform: Transform
    identifier: str


class Quantity(NamedTuple):
    type: QuantityType
    dimension: Dimension
    units: Tuple[Unit, ...]
    identifier: str


class _Unit(_ct.Structure):
    _fields_ = [
        ("type", _ct.c_uint32), ("quantity", _ct.c_uint32),
        ("scale", _ct.c_double), ("offset", _ct.c_double),
        ("symbol", _ct.c_char_p), ("transform", _ct.c_uint32),
        ("identifier", _ct.c_char_p),
    ]

    def copy(self):
        return Unit(UnitType(self.type), QuantityType(self.quantity), self.scale,
                    self.offset, self.symbol.decode(), Transform(self.transform),
                    self.identifier.decode())


class _UnitSpan(_ct.Structure):
    _fields_ = [("data", _ct.POINTER(_Unit)), ("size", _ct.c_size_t)]


class _Quantity(_ct.Structure):
    _fields_ = [
        ("type", _ct.c_uint32), ("dimension", _ct.c_int8 * 7),
        ("units", _UnitSpan), ("identifier", _ct.c_char_p),
    ]

    def copy(self):
        units = tuple(self.units.data[i].copy() for i in range(self.units.size))
        return Quantity(QuantityType(self.type), Dimension(*self.dimension),
                        units, self.identifier.decode())


_filename = {
    "win32": "metaunits_native.dll",
    "darwin": "libmetaunits_native.dylib",
}.get(_sys.platform, "libmetaunits_native.so")
_lib = _ct.CDLL(str(Path(__file__).resolve().with_name(_filename)))


def _bind(name, result, *args):
    function = getattr(_lib, name)
    function.argtypes = args
    function.restype = result
    return function


if _bind("mu_configuration_id", _ct.c_char_p)() != CONFIGURATION_ID.encode():
    raise ImportError("MetaUnits catalog or ABI mismatch. Reinstall the entire package.")

_convert = _bind("mu_convert", _ct.c_double, _ct.c_uint32, _ct.c_uint32, _ct.c_double)
_compatible = _bind("mu_is_compatible", _ct.c_int32, _ct.c_uint32, _ct.c_uint32)
_get_unit = _bind("mu_get_unit", _ct.POINTER(_Unit), _ct.c_uint32)
_get_quantity = _bind("mu_get_quantity", _ct.POINTER(_Quantity), _ct.c_uint32)
_find_unit = _bind("mu_find_unit", _ct.POINTER(_Unit), _ct.c_char_p)
_find_quantity = _bind("mu_find_quantity", _ct.POINTER(_Quantity), _ct.c_char_p)


def _id(member, expected):
    if not isinstance(member, expected):
        raise TypeError(f"Expected {expected.__name__}, got {type(member).__name__}")
    return member.value


def convert(source: UnitType, target: UnitType, value: float) -> float:
    """Convert between units of one quantity. Incompatible units yield NaN."""
    return _convert(_id(source, UnitType), _id(target, UnitType), value)


def is_compatible(source: UnitType, target: UnitType) -> bool:
    return bool(_compatible(_id(source, UnitType), _id(target, UnitType)))


def get_unit(unit: UnitType) -> Unit:
    return _get_unit(_id(unit, UnitType)).contents.copy()


def get_quantity(quantity: QuantityType) -> Quantity:
    return _get_quantity(_id(quantity, QuantityType)).contents.copy()


def find_unit(identifier: str) -> Optional[Unit]:
    record = _find_unit(identifier.encode()) if "\0" not in identifier else None
    return record.contents.copy() if record else None


def find_quantity(identifier: str) -> Optional[Quantity]:
    record = _find_quantity(identifier.encode()) if "\0" not in identifier else None
    return record.contents.copy() if record else None


def get_units() -> Tuple[Unit, ...]:
    return tuple(map(get_unit, UnitType))


def get_quantities() -> Tuple[Quantity, ...]:
    return tuple(map(get_quantity, QuantityType))


def get_compatible_units(quantity: QuantityType) -> Tuple[Unit, ...]:
    return get_quantity(quantity).units
