namespace MetaUnits
{
    public readonly struct Quantity
    {
        public QuantityType Type { get; }
        public Dimension Dimension { get; }
        public Unit[] Units { get; }

        internal Quantity(NativeQuantity value)
        {
            Type = value.Type;
            Dimension = new Dimension(value.Dimension);
            Units = MetaUnits.Units.CopyUnits(value.Units);
        }
    }
}
