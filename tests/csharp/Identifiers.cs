using MetaUnits;

static void Check(bool value)
{
    if (!value) throw new Exception("MetaUnits C# identifier check failed");
}

foreach (Unit unit in Units.GetUnits())
{
    Check(unit.Identifier == unit.Type.ToString());
    Check(Units.TryFindUnit(unit.Identifier, out Unit found));
    Check(found.Type == unit.Type && found.Symbol == unit.Symbol && found.Scale == unit.Scale);
}

Quantity[] quantities = Units.GetQuantities();
Check(quantities.Length == 3);
foreach (Quantity quantity in quantities)
{
    Check(quantity.Identifier == quantity.Type.ToString());
    Check(Units.GetQuantity(quantity.Type).Identifier == quantity.Identifier);
    Check(Units.TryFindQuantity(quantity.Identifier, out Quantity found));
    Check(found.Type == quantity.Type && found.Units.Length == quantity.Units.Length);
    foreach (Unit unit in quantity.Units)
        Check(unit.Quantity == quantity.Type && unit.Identifier == unit.Type.ToString());
}

Check(string.Join(' ', Units.GetCompatibleUnits(QuantityType.Pressure).Select(unit => unit.Identifier))
    == "Pa_1 pa Pa Pa2 Pa10 MPa kPa");
Check(Units.GetUnit(UnitType.kg_per_m3).Symbol == "kg/m³");

foreach (string? missing in new[] { null, "", "PA", "Pa1", " Pa", "zzz", "Pa\0", "Pa\0x", "кПа" })
{
    Check(!Units.TryFindUnit(missing, out _));
    Check(!Units.TryFindQuantity(missing, out _));
}
Check(!Units.TryFindQuantity("Density\0", out _));
