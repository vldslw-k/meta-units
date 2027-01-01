using System;
using System.Runtime.InteropServices;

namespace MetaUnits
{
    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeDimension
    {
        internal sbyte M, Kg, S, A, K, Mol, Cd;
    }

    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeUnit
    {
        internal UnitType Type;
        internal QuantityType Quantity;
        internal double Scale, Offset;
        internal IntPtr Symbol;
        internal Transform Transform;
        internal IntPtr Identifier;
    }

    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeSpan
    {
        internal IntPtr Data;
        internal UIntPtr Size;
    }

    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeQuantity
    {
        internal QuantityType Type;
        internal NativeDimension Dimension;
        internal NativeSpan Units;
        internal IntPtr Identifier;
    }

    internal static class NativeMethods
    {
        private const string Library = "metaunits_native";

        // Check before reading any native record or passing a numeric unit ID.
        static NativeMethods()
        {
            if (Marshal.PtrToStringUTF8(ConfigurationId()) != MetaUnitsCatalog.Id)
                throw new InvalidOperationException(
                    "MetaUnits catalog or ABI mismatch. Rebuild and deploy the managed and native libraries together.");
        }

        [DllImport(Library, EntryPoint = "mu_configuration_id", CallingConvention = CallingConvention.Cdecl)]
        private static extern IntPtr ConfigurationId();

        [DllImport(Library, EntryPoint = "mu_get_unit", CallingConvention = CallingConvention.Cdecl)]
        internal static extern IntPtr GetUnit(UnitType type);
        [DllImport(Library, EntryPoint = "mu_get_quantity", CallingConvention = CallingConvention.Cdecl)]
        internal static extern IntPtr GetQuantity(QuantityType type);
        [DllImport(Library, EntryPoint = "mu_find_unit", CallingConvention = CallingConvention.Cdecl)]
        internal static extern IntPtr FindUnit([MarshalAs(UnmanagedType.LPUTF8Str)] string identifier);
        [DllImport(Library, EntryPoint = "mu_find_quantity", CallingConvention = CallingConvention.Cdecl)]
        internal static extern IntPtr FindQuantity([MarshalAs(UnmanagedType.LPUTF8Str)] string identifier);
        [DllImport(Library, EntryPoint = "mu_get_units", CallingConvention = CallingConvention.Cdecl)]
        internal static extern NativeSpan GetUnits();
        [DllImport(Library, EntryPoint = "mu_get_quantities", CallingConvention = CallingConvention.Cdecl)]
        internal static extern NativeSpan GetQuantities();
        [DllImport(Library, EntryPoint = "mu_get_compatible_units", CallingConvention = CallingConvention.Cdecl)]
        internal static extern NativeSpan GetCompatibleUnits(QuantityType quantity);
        [DllImport(Library, EntryPoint = "mu_is_compatible", CallingConvention = CallingConvention.Cdecl)]
        internal static extern int IsCompatible(UnitType from, UnitType to);
        [DllImport(Library, EntryPoint = "mu_convert", CallingConvention = CallingConvention.Cdecl)]
        internal static extern double Convert(UnitType from, UnitType to, double value);
    }
}
