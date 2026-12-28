using System.Globalization;
using MetaUnits;

namespace Reports;

public static class PressureReport
{
    public static string Format(double value, UnitType source, UnitType target) => string.Create(
        CultureInfo.InvariantCulture,
        $"{UnitsApi.Convert(source, target, value):F3} {UnitsApi.GetUnit(target).Symbol}");
}
