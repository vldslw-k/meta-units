using MetaUnits;
using Physics;
using Reports;

var (value, unit) = Hydrostatics.WaterColumnPressure(1.0);
Console.WriteLine(PressureReport.Format(value, unit, UnitType.mmH2O));
