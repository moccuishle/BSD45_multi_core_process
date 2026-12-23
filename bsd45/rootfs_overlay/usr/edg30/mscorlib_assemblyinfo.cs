// Hand-written equivalent of SSCLI env/bin/assemblyattributes.cspp output for mscorlib.
// Values follow palrt/inc/{asm_version.h,version.h,fxverstrings.h} and bcl/sources
// (ALLOW_PARTIALTRUSTCALLS=1, COM_VISIBLE=0, CLS_COMPLIANT unset).
using System;
using System.Reflection;
using System.Resources;
using System.Runtime.InteropServices;
using System.Security;

[assembly: ComVisible(false)]
[assembly: AllowPartiallyTrustedCallers]
[assembly: AssemblyTitle("mscorlib.dll")]
[assembly: AssemblyDescription("mscorlib.dll")]
[assembly: AssemblyDefaultAlias("mscorlib.dll")]
[assembly: AssemblyCompany("Microsoft Corporation")]
[assembly: AssemblyProduct("Microsoft\u00AE .NET Framework")]
[assembly: AssemblyCopyright("\u00A9 Microsoft Corporation.  All rights reserved.")]
[assembly: AssemblyVersion("2.0.0.0")]
[assembly: AssemblyFileVersion("2.0.50826.0")]
[assembly: AssemblyInformationalVersion("2.0.50826.0")]
[assembly: SatelliteContractVersion("2.0.0.0")]
[assembly: NeutralResourcesLanguageAttribute("en-US")]
