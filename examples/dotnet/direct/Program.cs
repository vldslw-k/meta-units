using MetaUnits;

double pressure = UnitsApi.Convert(UnitType.kPa, UnitType.mmH2O, 1.0);
Console.WriteLine($"{pressure:F3} mmH2O");
