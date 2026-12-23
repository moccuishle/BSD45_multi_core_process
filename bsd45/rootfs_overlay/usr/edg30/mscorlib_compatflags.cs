// Expanded form of clr/src/bcl/system/compatibilityflags.cs
// (COMPATFLAGDEF from clr/src/inc/compatibilityflagsdef.h, in order).
namespace System
{
    internal enum CompatibilityFlag
    {
        SwallowUnhandledExceptions,
        NullReferenceExceptionOnAV,
        EagerlyGenerateRandomAsymmKeys,
        FullTrustListAssembliesInGac,
        DateTimeParseIgnorePunctuation,
        OnlyGACDomainNeutral,
        DisableReplacementCustomCulture,
    }
}
