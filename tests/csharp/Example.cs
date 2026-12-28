using MetaUnits;

if (Units.GetUnits().Length != 6 || Units.GetQuantities().Length != 4)
    throw new Exception("Unexpected custom catalog");
if (Units.GetUnit(UnitType.C).Symbol != "°C" || Units.GetQuantity(QuantityType.Pressure).Units.Length != 2)
    throw new Exception("Unexpected custom catalog metadata");
if (Units.Convert(UnitType.kPa, UnitType.Pa, 1.0) != 1000.0)
    throw new Exception("Unexpected custom catalog conversion");