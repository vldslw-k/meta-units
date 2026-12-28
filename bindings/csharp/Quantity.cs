using System.Runtime.InteropServices;

namespace MetaUnits
{
    public readonly struct Quantity
    {
        public QuantityType Type { get; }
        public Dimension Dimension { get; }
        public Unit[] Units { get; }
        public string Identifier { get; }

        internal Quantity(NativeQuantity value)
        {
            Type = value.Type;
            Dimension = new Dimension(value.Dimension);
            Units = MetaUnits.Units.CopyUnits(value.Units);
            Identifier = Marshal.PtrToStringUTF8(value.Identifier) ?? string.Empty;
        }
    }
}
