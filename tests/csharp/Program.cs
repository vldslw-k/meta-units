using MetaUnits;

static void Check(bool value)
{
    if (!value) throw new Exception("MetaUnits C# check failed");
}

static void Near(double value, double expected)
{
    Check(Math.Abs(value - expected) < 1e-10 * (1 + Math.Abs(expected)));
}

Check(UnitsApi.GetUnit(UnitType.C).Symbol == "°C");
Check(UnitsApi.GetUnit(UnitType.C).Transform == Transform.Affine);
Check(UnitsApi.GetUnit(UnitType.dBm).Transform == Transform.Exp10);
Check(UnitsApi.GetUnit(UnitType.slope_percent).Transform == Transform.Atan);
Check(UnitsApi.GetUnit(UnitType.mm).Transform == Transform.Linear);
Check(UnitsApi.GetQuantity(QuantityType.Pressure).Dimension.M == -1);
Check(UnitsApi.GetQuantity(QuantityType.Pressure).Dimension.Kg == 1);
Check(UnitsApi.GetQuantity(QuantityType.Pressure).Dimension.S == -2);
Check(UnitsApi.GetQuantity(QuantityType.UserDefined).Units.Length == 0);
Check(UnitsApi.GetUnits().Any(unit => unit.Type == UnitType.dBm));
Check(UnitsApi.GetQuantities().Any(quantity => quantity.Type == QuantityType.Angle));
Check(UnitsApi.GetCompatibleUnits(QuantityType.Length).Any(unit => unit.Type == UnitType.mm));
Check(UnitsApi.GetCompatibleUnits((QuantityType)uint.MaxValue).Length == 0);
Check(UnitsApi.IsCompatible(UnitType.C, UnitType.K));
Check(!UnitsApi.IsCompatible(UnitType.C, UnitType.delta_C));
Check(!UnitsApi.IsCompatible((UnitType)uint.MaxValue, UnitType.K));
Near(UnitsApi.Convert(UnitType.kPa, UnitType.Pa, 1), 1000);
Near(UnitsApi.Convert(UnitType.C, UnitType.K, 0), 273.15);
Near(UnitsApi.Convert(UnitType.slope_percent, UnitType.degree, 100), 45);
Near(UnitsApi.Convert(UnitType.dBm, UnitType.W, 30), 1);
Check(double.IsNaN(UnitsApi.Convert(UnitType.C, UnitType.Pa, 1)));

try { UnitsApi.GetUnit((UnitType)uint.MaxValue); throw new Exception("Invalid unit accepted"); }
catch (ArgumentOutOfRangeException) { }
try { UnitsApi.GetQuantity((QuantityType)uint.MaxValue); throw new Exception("Invalid quantity accepted"); }
catch (ArgumentOutOfRangeException) { }