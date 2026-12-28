using MetaUnits;

static void Check(bool value)
{
    if (!value) throw new Exception("MetaUnits C# check failed");
}

static void Near(double value, double expected)
{
    Check(Math.Abs(value - expected) < 1e-10 * (1 + Math.Abs(expected)));
}

Check(Units.GetUnit(UnitType.C).Symbol == "°C");
Check(Units.GetUnit(UnitType.C).Transform == Transform.Affine);
Check(Units.GetUnit(UnitType.dBm).Transform == Transform.Exp10);
Check(Units.GetUnit(UnitType.slope_percent).Transform == Transform.Atan);
Check(Units.GetUnit(UnitType.mm).Transform == Transform.Linear);
Check(Units.GetQuantity(QuantityType.Pressure).Dimension.M == -1);
Check(Units.GetQuantity(QuantityType.Pressure).Dimension.Kg == 1);
Check(Units.GetQuantity(QuantityType.Pressure).Dimension.S == -2);
Check(Units.GetQuantity(QuantityType.UserDefined).Units.Length == 0);
Check(Units.GetUnits().Any(unit => unit.Type == UnitType.dBm));
Check(Units.GetQuantities().Any(quantity => quantity.Type == QuantityType.Angle));
Check(Units.GetCompatibleUnits(QuantityType.Length).Any(unit => unit.Type == UnitType.mm));
Check(Units.GetCompatibleUnits((QuantityType)uint.MaxValue).Length == 0);
Check(Units.IsCompatible(UnitType.C, UnitType.K));
Check(!Units.IsCompatible(UnitType.C, UnitType.delta_C));
Check(!Units.IsCompatible((UnitType)uint.MaxValue, UnitType.K));
Near(Units.Convert(UnitType.kPa, UnitType.Pa, 1), 1000);
Near(Units.Convert(UnitType.C, UnitType.K, 0), 273.15);
Near(Units.Convert(UnitType.slope_percent, UnitType.degree, 100), 45);
Near(Units.Convert(UnitType.dBm, UnitType.W, 30), 1);
Check(double.IsNaN(Units.Convert(UnitType.C, UnitType.Pa, 1)));

try { Units.GetUnit((UnitType)uint.MaxValue); throw new Exception("Invalid unit accepted"); }
catch (ArgumentOutOfRangeException) { }
try { Units.GetQuantity((QuantityType)uint.MaxValue); throw new Exception("Invalid quantity accepted"); }
catch (ArgumentOutOfRangeException) { }