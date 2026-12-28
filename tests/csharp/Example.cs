using MetaUnits;

if (UnitsApi.GetUnits().Length != 6 || UnitsApi.GetQuantities().Length != 4)
    throw new Exception("Unexpected custom catalog");
if (UnitsApi.GetUnit(UnitType.C).Symbol != "°C" || UnitsApi.GetQuantity(QuantityType.Pressure).Units.Length != 2)
    throw new Exception("Unexpected custom catalog metadata");
if (UnitsApi.Convert(UnitType.kPa, UnitType.Pa, 1.0) != 1000.0)
    throw new Exception("Unexpected custom catalog conversion");