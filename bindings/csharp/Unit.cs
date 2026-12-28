using System.Runtime.InteropServices;

namespace MetaUnits
{
    public readonly struct Unit
    {
        public UnitType Type { get; }
        public QuantityType Quantity { get; }
        public double Scale { get; }
        public double Offset { get; }
        public string Symbol { get; }
        public Transform Transform { get; }

        internal Unit(NativeUnit value)
        {
            Type = value.Type;
            Quantity = value.Quantity;
            Scale = value.Scale;
            Offset = value.Offset;
            Symbol = Marshal.PtrToStringUTF8(value.Symbol) ?? string.Empty;
            Transform = value.Transform;
        }
    }
}
