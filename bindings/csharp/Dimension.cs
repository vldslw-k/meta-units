namespace MetaUnits
{
    public readonly struct Dimension
    {
        public sbyte M { get; }
        public sbyte Kg { get; }
        public sbyte S { get; }
        public sbyte A { get; }
        public sbyte K { get; }
        public sbyte Mol { get; }
        public sbyte Cd { get; }

        internal Dimension(NativeDimension value)
        {
            M = value.M; Kg = value.Kg; S = value.S; A = value.A;
            K = value.K; Mol = value.Mol; Cd = value.Cd;
        }
    }
}
