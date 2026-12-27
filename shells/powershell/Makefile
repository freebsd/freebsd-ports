PORTNAME=	powershell
DISTVERSIONPREFIX=v
DISTVERSION=	7.6.10
PORTREVISION=	1
CATEGORIES=	shells

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Microsoft's shell with support for .NET objects
WWW=		https://microsoft.com/PowerShell

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	dotnet>=${DOTNET_VER}:lang/dotnet
LIB_DEPENDS=	libunwind.so.11:devel/libunwind-devel
RUN_DEPENDS=	dotnet:lang/dotnet-host \
		terminfo-db>0:misc/terminfo-db \
		${LOCALBASE}/lib/powershell/libpsl-native.so:shells/libpowershell-native \
		${LOCALBASE}/lib/libicuuc.so:devel/icu

USES=		cpe gssapi:mit inotify ssl:run

CPE_VENDOR=	microsoft

USE_GITHUB=	yes
GH_ACCOUNT=	PowerShell
GH_PROJECT=	PowerShell

DOTNET_VER=	10.0.15
DOTNET_ARCH=	${ARCH:S/amd64/x64/:S/aarch64/arm64/:S/powerpc64le/ppc64le/}

NUGET_GROUPS=	NUGET PWSH
NUGET_NUPKGS=	DotNetAnalyzers.DocumentationAnalyzers:1.0.0-beta.59 \
		DotNetAnalyzers.DocumentationAnalyzers.Unstable:1.0.0.59 \
		JetBrains.Annotations:2021.2.0 \
		Json.More.Net:2.1.1 \
		JsonPointer.Net:5.3.1 \
		JsonSchema.Net:7.4.0 \
		Markdig.Signed:0.44.0 \
		Microsoft.ApplicationInsights:2.23.0 \
		Microsoft.Bcl.AsyncInterfaces:${DOTNET_VER} \
		Microsoft.CodeAnalysis.Analyzers:3.11.0 \
		Microsoft.CodeAnalysis.Analyzers:5.3.0 \
		Microsoft.CodeAnalysis.Common:5.0.0 \
		Microsoft.CodeAnalysis.CSharp:5.0.0 \
		Microsoft.Extensions.ObjectPool:${DOTNET_VER} \
		Microsoft.Management.Infrastructure:3.0.0 \
		Microsoft.Management.Infrastructure.Runtime.Unix:3.0.0 \
		Microsoft.Management.Infrastructure.Runtime.Win:3.0.0 \
		Microsoft.NETCore.Platforms:7.0.4 \
		Microsoft.PowerShell.MarkdownRender:7.2.1 \
		Microsoft.PowerShell.Native:700.0.2 \
		Microsoft.Security.Extensions:1.4.0 \
		Microsoft.Win32.Registry:5.0.0 \
		Microsoft.Win32.Registry.AccessControl:${DOTNET_VER} \
		Microsoft.Win32.SystemEvents:${DOTNET_VER} \
		Microsoft.Windows.Compatibility:${DOTNET_VER} \
		NETStandard.Library:2.0.3 \
		Newtonsoft.Json:13.0.4 \
		runtime.linux-arm.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-arm64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-x64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.android-arm.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.android-arm64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.android-x64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.android-x86.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-bionic-arm64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-bionic-x64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-musl-arm.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-musl-arm64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.linux-musl-x64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.maccatalyst-arm64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.maccatalyst-x64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.native.System.Data.SqlClient.sni:4.4.0 \
		runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.osx-arm64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.osx-x64.runtime.native.System.IO.Ports:${DOTNET_VER} \
		runtime.win-arm64.runtime.native.System.Data.SqlClient.sni:4.4.0 \
		runtime.win-x64.runtime.native.System.Data.SqlClient.sni:4.4.0 \
		runtime.win-x86.runtime.native.System.Data.SqlClient.sni:4.4.0 \
		StyleCop.Analyzers:1.2.0-beta.556 \
		StyleCop.Analyzers.Unstable:1.2.0.556 \
		System.Buffers:4.6.1 \
		System.CodeDom:${DOTNET_VER} \
		System.Collections.Immutable:${DOTNET_VER} \
		System.Collections.Immutable:8.0.0 \
		System.ComponentModel.Composition:${DOTNET_VER} \
		System.ComponentModel.Composition.Registration:${DOTNET_VER} \
		System.Configuration.ConfigurationManager:${DOTNET_VER} \
		System.Data.Odbc:${DOTNET_VER} \
		System.Data.OleDb:${DOTNET_VER} \
		System.Data.SqlClient:4.9.1 \
		System.Diagnostics.DiagnosticSource:${DOTNET_VER} \
		System.Diagnostics.EventLog:${DOTNET_VER} \
		System.Diagnostics.PerformanceCounter:${DOTNET_VER} \
		System.DirectoryServices:${DOTNET_VER} \
		System.DirectoryServices.AccountManagement:${DOTNET_VER} \
		System.DirectoryServices.Protocols:${DOTNET_VER} \
		System.Drawing.Common:${DOTNET_VER} \
		System.Formats.Asn1:6.0.0 \
		System.IO.Packaging:${DOTNET_VER} \
		System.IO.Ports:${DOTNET_VER} \
		System.Management:${DOTNET_VER} \
		System.Memory:4.6.3 \
		System.Net.Http.WinHttpHandler:${DOTNET_VER} \
		System.Numerics.Vectors:4.6.1 \
		System.Private.ServiceModel:4.10.3 \
		System.Reflection.Context:${DOTNET_VER} \
		System.Reflection.DispatchProxy:4.7.1 \
		System.Reflection.Metadata:${DOTNET_VER} \
		System.Runtime.Caching:${DOTNET_VER} \
		System.Runtime.CompilerServices.Unsafe:6.1.2 \
		System.Security.AccessControl:6.0.1 \
		System.Security.Cryptography.Pkcs:${DOTNET_VER} \
		System.Security.Cryptography.ProtectedData:${DOTNET_VER} \
		System.Security.Cryptography.Xml:${DOTNET_VER} \
		System.Security.Permissions:${DOTNET_VER} \
		System.Security.Principal.Windows:5.0.0 \
		System.ServiceModel.Duplex:6.0.0 \
		System.ServiceModel.Http:10.0.652802 \
		System.ServiceModel.NetFramingBase:10.0.652802 \
		System.ServiceModel.NetTcp:10.0.652802 \
		System.ServiceModel.Primitives:10.0.652802 \
		System.ServiceModel.Security:6.0.0 \
		System.ServiceModel.Syndication:${DOTNET_VER} \
		System.ServiceProcess.ServiceController:${DOTNET_VER} \
		System.Speech:${DOTNET_VER} \
		System.Text.Encoding.CodePages:7.0.0 \
		System.Text.Encoding.CodePages:8.0.0 \
		System.Text.Encoding.CodePages:${DOTNET_VER} \
		System.Text.Encodings.Web:6.0.0 \
		System.Text.Encodings.Web:${DOTNET_VER} \
		System.Text.Json:6.0.9 \
		System.Threading.AccessControl:${DOTNET_VER} \
		System.Threading.Tasks.Extensions:4.6.3 \
		System.Web.Services.Description:8.1.2 \
		System.Windows.Extensions:${DOTNET_VER} \
		Humanizer.Core:2.14.1
PWSH_NUPKGS=	Microsoft.PowerShell.PSResourceGet:1.0.3 \
		PSReadLine:2.3.4 \
		PowerShellGet:3.0.23-beta23

PWSH_MOD_EXTRACT_ARGS=	-x "\[Content_Types\].xml" \
			-x "_*/*" \
			-x "package/*" \
			-x "*.txt" \
			-x "*.nuspec"

DOTNET_CMD=	${SETENV} HOME=${WRKDIR} ${LOCALBASE}/bin/dotnet

.include <bsd.port.options.mk>

.if ${ARCH} == powerpc64le
PLIST_SUB+=	CORECLR="@comment " MONO=
.else
PLIST_SUB+=	CORECLR= MONO="@comment "
.endif

post-extract:
	${MKDIR} ${WRKSRC}/src/Microsoft.PowerShell.SDK/obj
	${CP} ${FILESDIR}/Microsoft.PowerShell.SDK.csproj.TypeCatalog.targets \
		${WRKSRC}/src/Microsoft.PowerShell.SDK/obj

post-patch:
	${REINPLACE_CMD} -e 's|%%NUGET_DISTDIR%%|${DISTDIR}/${NUGET_DISTSUBDIR}|' \
		-e 's|%%LOCALBASE%%|${LOCALBASE}|' \
		${WRKSRC}/nuget.config
	${REINPLACE_CMD} -e 's|%%PORTVERSION%%|${PORTVERSION}|' \
		${WRKSRC}/PowerShell.Common.props
	${REINPLACE_CMD} -e 's|10.0.404|10.0.115|' ${WRKSRC}/global.json

do-build:
	cd ${WRKSRC}/src/ResGen && \
		${DOTNET_CMD} restore --packages ${WRKDIR}/packages && \
		${DOTNET_CMD} build --no-restore && \
		${DOTNET_CMD} run --no-restore
	cd ${WRKSRC}/src/powershell-unix && \
		${DOTNET_CMD} restore --packages ${WRKDIR}/packages
	cd ${WRKSRC}/src && \
		${DOTNET_CMD} msbuild \
			Microsoft.PowerShell.SDK/Microsoft.PowerShell.SDK.csproj \
			/t:_GetDependencies \
			/p:DesignTimeBuild=true \
			/p:_DependencyFile=${WRKSRC}/src/TypeCatalogGen/powershell.inc \
			/nologo
	cd ${WRKSRC}/src/TypeCatalogGen && \
		${DOTNET_CMD} restore --packages ${WRKDIR}/packages && \
		${DOTNET_CMD} dotnet build --no-restore && \
		${DOTNET_CMD} run --no-restore \
			../System.Management.Automation/CoreCLR/CorePsTypeCatalog.cs \
			powershell.inc
	cd ${WRKSRC}/src/powershell-unix && \
		${DOTNET_CMD} publish --packages ${WRKDIR}/packages -c Release \
			-r freebsd.${_OSVERSION_MAJOR}-${DOTNET_ARCH} -o bin/publish \
			--sc -p:PublishReadyToRun=false

do-install:
	${CP} -r ${WRKSRC}/src/powershell-unix/bin/publish \
		${STAGEDIR}${PREFIX}/lib/powershell
	${RLN} ${STAGEDIR}${PREFIX}/lib/powershell ${STAGEDIR}${PREFIX}/lib/powershell/ref
	${LN} -s ../lib/powershell/pwsh ${STAGEDIR}${PREFIX}/bin

post-install:
.for m in ${PWSH_NUPKGS}
	${UNZIP_NATIVE_CMD} ${PWSH_MOD_EXTRACT_ARGS} \
		-d ${STAGEDIR}${PREFIX}/lib/powershell/Modules/${m:C/:.*//} \
		${DISTDIR}/nuget/${m:C/:.*//:tl}.${m:C/.*://:tl}.nupkg
.endfor

.include "nuget.mk"
.include <bsd.port.mk>
