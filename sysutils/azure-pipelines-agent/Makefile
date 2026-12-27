PORTNAME=	azure-pipelines-agent
DISTVERSION=	5.283.1
CATEGORIES=	sysutils
MASTER_SITES=	https://vstsagenttools.blob.core.windows.net/tools/l1Tasks/:test
DISTFILES=	2df61bcf-06dd-43f4-b8e1-98b774607c7f.zip:test
EXTRACT_ONLY=	${_DISTFILES:N${_NUPKG_PREFIX}*.nupkg:N2df61bcf-06dd-43f4-b8e1-98b774607c7f.zip}

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Set up and run Azure Pipelines jobs

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		curl:ftp/curl \
		dotnet>=${DOTNET_VER:R:R}:lang/dotnet
TEST_DEPENDS=	git:devel/git

USES=		inotify nodejs:24,run shebangfix

USE_GITHUB=	yes
GH_ACCOUNT=	arrowd
GH_TAGNAME=	freebsd/v${DISTVERSION}
COMMIT_HASH=	2d408e314fdb7aed11ad36871d5c08b8c52c38b9

SHEBANG_FILES=	src/dev.sh \
		src/Misc/layoutbin/*.sh \
		src/Misc/layoutbin/*.sh.template \
		src/Misc/layoutroot/*.sh

DOTNET_VER=	10.0.15
DOTNET_ARCH=	${ARCH:S/amd64/x64/:S/aarch64/arm64/:S/powerpc64le/ppc64le/}
DOTNET_RID=	freebsd.${_OSVERSION_MAJOR}-${DOTNET_ARCH}

NUGET_GROUPS=	NUGET AZUREPKG
NUGET_NUPKGS=	Azure.Core:1.65.0 \
		Azure.Identity:1.21.0 \
		Azure.Monitor.OpenTelemetry.Exporter:1.10.0 \
		Castle.Core:5.2.1 \
		CommandLineParser:2.9.1 \
		DotNet.Glob:3.1.3 \
		Microsoft.ApplicationInsights:3.2.0 \
		Microsoft.AspNet.WebApi.Client:6.0.0 \
		Microsoft.Azure.KeyVault.Core:3.0.5 \
		Microsoft.Azure.Storage.Blob:11.2.3 \
		Microsoft.Azure.Storage.Common:11.2.3 \
		Microsoft.Azure.Storage.DataMovement:2.0.5 \
		Microsoft.Azure.Storage.File:11.2.3 \
		Microsoft.Bcl.AsyncInterfaces:${DOTNET_VER} \
		Microsoft.Bcl.Cryptography:${DOTNET_VER} \
		Microsoft.CodeCoverage:18.12.0 \
		Microsoft.Data.SqlClient.Extensions.Abstractions:8.0.0 \
		Microsoft.Data.SqlClient.Internal.Logging:8.0.0 \
		Microsoft.Data.SqlClient.SNI.runtime:8.0.0 \
		Microsoft.Data.SqlClient:8.0.0 \
		Microsoft.Extensions.Caching.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.Caching.Memory:${DOTNET_VER} \
		Microsoft.Extensions.Configuration.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.Configuration.Binder:${DOTNET_VER} \
		Microsoft.Extensions.Configuration.EnvironmentVariables:${DOTNET_VER} \
		Microsoft.Extensions.Configuration:${DOTNET_VER} \
		Microsoft.Extensions.DependencyInjection.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.DependencyInjection:${DOTNET_VER} \
		Microsoft.Extensions.Diagnostics.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.FileProviders.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.Hosting.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.Logging.Abstractions:${DOTNET_VER} \
		Microsoft.Extensions.Logging.Configuration:${DOTNET_VER} \
		Microsoft.Extensions.Logging:${DOTNET_VER} \
		Microsoft.Extensions.ObjectPool:${DOTNET_VER} \
		Microsoft.Extensions.Options.ConfigurationExtensions:${DOTNET_VER} \
		Microsoft.Extensions.Options:${DOTNET_VER} \
		Microsoft.Extensions.Primitives:${DOTNET_VER} \
		Microsoft.Identity.Client.Broker:4.92.0 \
		Microsoft.Identity.Client.Extensions.Msal:4.92.0 \
		Microsoft.Identity.Client.NativeInterop:0.20.7 \
		Microsoft.Identity.Client:4.92.0 \
		Microsoft.IdentityModel.Abstractions:8.23.0 \
		Microsoft.IdentityModel.JsonWebTokens:8.23.0 \
		Microsoft.IdentityModel.Logging:8.23.0 \
		Microsoft.IdentityModel.Tokens:8.23.0 \
		Microsoft.NET.Test.Sdk:18.12.0 \
		Microsoft.NETCore.Platforms:7.0.4 \
		Microsoft.Rest.ClientRuntime.Azure:3.3.19 \
		Microsoft.Rest.ClientRuntime:2.3.24 \
		Microsoft.Security.Utilities.Core:1.21.0 \
		Microsoft.SqlServer.Server:1.0.0 \
		Microsoft.TeamFoundation.DistributedTask.Common.Contracts:20.256.2 \
		Microsoft.TeamFoundationServer.Client:20.256.2 \
		Microsoft.TestPlatform.ObjectModel:18.12.0 \
		Microsoft.TestPlatform.TestHost:18.12.0 \
		Microsoft.VisualStudio.Services.Client:20.256.2 \
		Microsoft.VisualStudio.Services.InteractiveClient:20.256.2 \
		Microsoft.VisualStudio.Threading.Analyzers:18.12.1 \
		Minimatch:2.0.0 \
		Mono.Posix.NETStandard:1.0.0 \
		Mono.Unix:7.1.0-final.1.21458.1 \
		Moq:4.21.0 \
		NETStandard.Library:2.0.3 \
		Newtonsoft.Json.Bson:1.0.3 \
		Newtonsoft.Json:13.0.4 \
		OpenTelemetry.Api.ProviderBuilderExtensions:1.21.0 \
		OpenTelemetry.Api:1.21.0 \
		OpenTelemetry.Extensions.Hosting:1.21.0 \
		OpenTelemetry.PersistentStorage.Abstractions:1.2.0 \
		OpenTelemetry.PersistentStorage.FileSystem:1.2.0 \
		OpenTelemetry:1.21.0 \
		RuntimeContracts.Analyzer:0.4.3 \
		RuntimeContracts:0.5.0 \
		System.ClientModel:1.17.0 \
		System.CodeDom:${DOTNET_VER} \
		System.ComponentModel.Annotations:5.0.0 \
		System.Configuration.ConfigurationManager:${DOTNET_VER} \
		System.Data.SqlClient:4.9.1 \
		System.Diagnostics.DiagnosticSource:11.0.0 \
		System.Diagnostics.EventLog:${DOTNET_VER} \
		System.IO.FileSystem.AccessControl:6.0.0-preview.5.21301.5 \
		System.IO.Pipelines:${DOTNET_VER} \
		System.IdentityModel.Tokens.Jwt:8.23.0 \
		System.Interactive.Async:7.0.1 \
		System.Linq.Async:7.0.1 \
		System.Management:${DOTNET_VER} \
		System.Memory.Data:${DOTNET_VER} \
		System.Reflection.TypeExtensions:4.7.0 \
		System.Security.Cryptography.Pkcs:${DOTNET_VER} \
		System.Security.Cryptography.ProtectedData:${DOTNET_VER} \
		System.Security.Cryptography.Xml:${DOTNET_VER} \
		System.Security.Principal.Windows:6.0.0-preview.5.21301.5 \
		System.ServiceModel.Primitives:10.1.0 \
		System.ServiceProcess.ServiceController:${DOTNET_VER} \
		System.Text.Encodings.Web:${DOTNET_VER} \
		System.Text.Json:${DOTNET_VER} \
		System.Threading.RateLimiting:${DOTNET_VER} \
		System.Xml.XPath.XmlDocument:4.7.0 \
		ncrontab.signed:3.4.0 \
		runtime.native.System.Data.SqlClient.sni:4.7.0 \
		runtime.win-arm64.runtime.native.System.Data.SqlClient.sni:4.4.0 \
		runtime.win-x64.runtime.native.System.Data.SqlClient.sni:4.4.0 \
		runtime.win-x86.runtime.native.System.Data.SqlClient.sni:4.4.0 \
		xunit.abstractions:2.0.3 \
		xunit.analyzers:2.3.0 \
		xunit.assert:2.9.3 \
		xunit.core:2.9.3 \
		xunit.extensibility.core:2.9.3 \
		xunit.extensibility.execution:2.9.3 \
		xunit.runner.visualstudio:4.0.1 \
		xunit:2.9.3

AZUREPKG_NUPKGS=	Microsoft.Artifacts.Authentication:0.2.2 \
			Microsoft.BuildXL.Cache.ContentStore.Hashing:0.1.0-20250109.1 \
			Microsoft.BuildXL.Cache.ContentStore.UtilitiesCore:0.1.0-20250109.1 \
			Microsoft.Windows.Debuggers.SymstoreInterop:1.0.1-netstandard2.0 \
			YamlDotNet.Signed:5.3.0 \
			azuredevops-testresultparser:1.0.2 \
			vss-api-netcore:0.5.270-private

TESTING_UNSAFE=	2 tests fail because they expect Node 20 and Node 24 to be present simultaneosly, \
		sometimes the testuite crashes due to https://github.com/libunwind/libunwind/issues/1125

.include <bsd.port.options.mk>

.if ${ARCH} == powerpc64le
PLIST_SUB+=	CORECLR="@comment " MONO=
.else
PLIST_SUB+=	CORECLR= MONO="@comment "
.endif

post-extract:
	@${MKDIR} ${WRKSRC}/_downloads/${DOTNET_RID}/netcore2x/vstsagenttools.blob.core.windows.net/tools/l1Tasks/
	${CP} ${DISTDIR}/2df61bcf-06dd-43f4-b8e1-98b774607c7f.zip \
		${WRKSRC}/_downloads/${DOTNET_RID}/netcore2x/vstsagenttools.blob.core.windows.net/tools/l1Tasks/

post-patch:
	${FIND} ${WRKSRC} -name NuGet.Config -delete
	${SED} -e 's|%%DISTDIR%%|${DISTDIR}|' -e 's|%%LOCALBASE%%|${LOCALBASE}|' \
		${PATCHDIR}/nuget.config.in > ${WRKSRC}/nuget.config

	${REINPLACE_CMD} \
		-e 's|$$(GitInfoCommitHash)|${COMMIT_HASH}|g' \
		-e 's|0000000000000000000000000000000000000000|${COMMIT_HASH}|g' \
		-e 's|$$(AgentVersion)|${DISTVERSION}|g' \
		${WRKSRC}/src/dir.proj

do-build:
	cd ${WRKSRC}/src && \
		${SETENV} HOME=${WRKDIR} ./dev.sh layout net${DOTNET_VER:R} Release ${DOTNET_RID}
	cd ${WRKSRC}/src && \
		${SETENV} HOME=${WRKDIR} ./dev.sh build net${DOTNET_VER:R} Release ${DOTNET_RID}
	cd ${WRKSRC}/src && \
		${SETENV} HOME=${WRKDIR} ./dev.sh package net${DOTNET_VER:R} Release ${DOTNET_RID}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${PORTNAME}
	cd ${STAGEDIR}${PREFIX}/${PORTNAME} && \
		${TAR} -xvf ${WRKSRC}/_package/${DOTNET_RID}/vsts-agent-${DOTNET_RID}-3.999.999.tar.gz

do-test:
	cd ${WRKSRC}/src && \
		${SETENV} HOME=${WRKDIR} ./dev.sh test net${DOTNET_VER:R} Release ${DOTNET_RID}

.include "nuget.mk"
.include <bsd.port.mk>
