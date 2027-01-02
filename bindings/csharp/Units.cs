#nullable enable

using System;
using System.Runtime.InteropServices;

namespace MetaUnits
{
    public static class Units
    {
        public static Unit GetUnit(UnitType type)
        {
            IntPtr pointer = NativeMethods.GetUnit(type);
            if (pointer == IntPtr.Zero) throw new ArgumentOutOfRangeException(nameof(type));
            return new Unit(Marshal.PtrToStructure<NativeUnit>(pointer));
        }

        public static Quantity GetQuantity(QuantityType type)
        {
            IntPtr pointer = NativeMethods.GetQuantity(type);
            if (pointer == IntPtr.Zero) throw new ArgumentOutOfRangeException(nameof(type));
            return new Quantity(Marshal.PtrToStructure<NativeQuantity>(pointer));
        }

        public static bool TryFindUnit(string? identifier, out Unit unit)
        {
            IntPtr pointer = IsSearchable(identifier) ? NativeMethods.FindUnit(identifier!) : IntPtr.Zero;
            unit = pointer == IntPtr.Zero ? default : new Unit(Marshal.PtrToStructure<NativeUnit>(pointer));
            return pointer != IntPtr.Zero;
        }

        public static bool TryFindQuantity(string? identifier, out Quantity quantity)
        {
            IntPtr pointer = IsSearchable(identifier) ? NativeMethods.FindQuantity(identifier!) : IntPtr.Zero;
            quantity = pointer == IntPtr.Zero ? default : new Quantity(Marshal.PtrToStructure<NativeQuantity>(pointer));
            return pointer != IntPtr.Zero;
        }

        // An embedded null would silently truncate the native string.
        private static bool IsSearchable(string? identifier) => identifier != null && identifier.IndexOf('\0') < 0;

        public static Unit[] GetUnits() => CopyUnits(NativeMethods.GetUnits());

        public static Quantity[] GetQuantities()
        {
            NativeSpan span = NativeMethods.GetQuantities();
            var result = new Quantity[checked((int)span.Size.ToUInt64())];
            int size = Marshal.SizeOf<NativeQuantity>();
            for (int index = 0; index < result.Length; ++index)
                result[index] = new Quantity(Marshal.PtrToStructure<NativeQuantity>(IntPtr.Add(span.Data, checked(index * size))));
            return result;
        }

        public static Unit[] GetCompatibleUnits(QuantityType quantity) => CopyUnits(NativeMethods.GetCompatibleUnits(quantity));
        public static bool IsCompatible(UnitType from, UnitType to) => NativeMethods.IsCompatible(from, to) != 0;
        public static double Convert(UnitType from, UnitType to, double value) => NativeMethods.Convert(from, to, value);

        internal static Unit[] CopyUnits(NativeSpan span)
        {
            var result = new Unit[checked((int)span.Size.ToUInt64())];
            int size = Marshal.SizeOf<NativeUnit>();
            for (int index = 0; index < result.Length; ++index)
                result[index] = new Unit(Marshal.PtrToStructure<NativeUnit>(IntPtr.Add(span.Data, checked(index * size))));
            return result;
        }
    }
}
