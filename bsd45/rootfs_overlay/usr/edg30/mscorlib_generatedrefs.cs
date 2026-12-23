// Hand-written equivalent of the SSCLI env/bin/assemblyrefs.cspp +
// assemblyattributes.cspp (ThisAssembly part) preprocessor output.
// Public keys/versions follow prebuilt/asmmeta/system.xml.asmmeta,
// env/bin/strongnamekey.inc and palrt/inc/version.h (rup = 50826).
using System;

internal class ThisAssembly {
    internal const string Title = "mscorlib.dll";
    internal const string Description = "mscorlib.dll";
    internal const string DefaultAlias = "mscorlib.dll";
    internal const string Copyright = "\u00A9 Microsoft Corporation.  All rights reserved.";
    internal const string Version = "2.0.0.0";
    internal const string InformationalVersion = "2.0.50826.0";
    internal const int DailyBuildNumber = 50826;
}

internal class AssemblyRef {
    internal const string EcmaPublicKey =
        "b77a5c561934e089";
    internal const string EcmaPublicKeyToken =
        "b77a5c561934e089";
    internal const string EcmaPublicKeyFull =
        "00000000000000000400000000000000";

    internal const string Mscorlib =
        "mscorlib, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b77a5c561934e089";
    internal const string System =
        "System, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b77a5c561934e089";
    internal const string SystemRuntimeRemoting =
        "System.Runtime.Remoting, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b77a5c561934e089";
    internal const string SystemXml =
        "System.Xml, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b77a5c561934e089";

    internal const string MicrosoftPublicKey =
        "b03f5f7f11d50a3a";
    internal const string MicrosoftPublicKeyToken =
        "b03f5f7f11d50a3a";
    internal const string MicrosoftPublicKeyFull =
        "002400000480000094000000060200000024000052534131000400000100010007d1fa57c4aed9f0a32e84aa0faefd0de9e8fd6aec8f87fb03766c834c99921eb23be79ad9d5dcc1dd9ad236132102900b723cf980957fc4e177108fc607774f29e8320e92ea05ece4e821c0a5efe8f1645c4c0c93c1ab99285d622caa652c1dfad63d745d6f2de5f17e5eaf0fc4963d261c8a12436518206dc093344d5ad293";

    internal const string SystemConfiguration =
        "System.Configuration, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b03f5f7f11d50a3a";
    internal const string SystemDesign =
        "System.Design, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b03f5f7f11d50a3a";
    internal const string SystemDrawing =
        "System.Drawing, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b03f5f7f11d50a3a";
    internal const string SystemRuntimeSerializationFormattersSoap =
        "System.Runtime.Serialization.Formatters.Soap, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b03f5f7f11d50a3a";

    internal const string ASPBrowserCapsPublicKey =
        "b7bd7678b977bd8f";
    internal const string ASPBrowserCapsFactory =
        "ASP.BrowserCapsFactory, Version=2.0.0.0, Culture=neutral, PublicKeyToken=b7bd7678b977bd8f";

    internal const string MicrosoftJScript =
        "Microsoft.JScript, Version=8.0.0.0, Culture=neutral, PublicKeyToken=b03f5f7f11d50a3a";
}
