using System.Globalization;
using MetaUnits;

namespace Reports;

public static class PressureReport
{
    public static string Format(double value, UnitType source, UnitType target) => string.Create(
        CultureInfo.InvariantCulture,
        $"{Units.Convert(source, target, value):F3} {Units.GetUnit(target).Symbol}");
}
