using MetaUnits;

namespace Physics;

public static class Hydrostatics
{
    public static (double Value, UnitType Unit) WaterColumnPressure(double depthMeters) =>
        (1000.0 * 9.80665 * depthMeters, UnitType.Pa);
}
