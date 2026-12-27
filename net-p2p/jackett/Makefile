PORTNAME=	jackett
DISTVERSIONPREFIX=	v
DISTVERSION=	0.24.3067
CATEGORIES=	net-p2p

MAINTAINER=	tremere@cainites.net
COMMENT=	Torznab proxy implementation of the Newznab API
WWW=		https://github.com/Jackett/Jackett

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	dotnet>=9.0.6:lang/dotnet
LIB_DEPENDS=	libbrotlidec.so:archivers/brotli \
		libinotify.so:devel/libinotify \
		libunwind.so:devel/libunwind
RUN_DEPENDS=	${LOCALBASE}/lib/libicuuc.so:devel/icu \
		dotnet:lang/dotnet-host

USES=		gssapi:mit ssl
USE_GITHUB=	yes
GH_ACCOUNT=	Jackett
GH_PROJECT=	Jackett
USE_RC_SUBR=	jackett

USERS=		jackett
GROUPS=		jackett

DOTNET_ARCH=	${ARCH:S/amd64/x64/:S/aarch64/arm64/:S/powerpc64le/ppc64le/}
DOTNET_NOWARN=	-p:NoWarn=1701%3B1702%3BASPDEPR005%3BASPDEPR008
DOTNET_TFM=	net10.0

DOTNET_CMD=	${SETENV} HOME=${WRKDIR} ${LOCALBASE}/bin/dotnet

.include "Makefile.nuget"
.include "../../shells/powershell/nuget.mk"

.include <bsd.port.options.mk>

.if ${ARCH} == powerpc64le
PLIST_SUB+=	CORECLR="@comment " MONO=
.else
PLIST_SUB+=	CORECLR= MONO="@comment "
.endif

post-patch:
	${REINPLACE_CMD} "s/0.0.0/${DISTVERSION}/" \
		${WRKSRC}/src/Jackett.Common/Jackett.Common.csproj
	${REINPLACE_CMD} "s|<TargetFrameworks>.*</TargetFrameworks>|<TargetFrameworks>${DOTNET_TFM}</TargetFrameworks>|" \
		${WRKSRC}/src/Jackett.Server/Jackett.Server.csproj \
		${WRKSRC}/src/Jackett.Common/Jackett.Common.csproj \
		${WRKSRC}/src/DateTimeRoutines/DateTimeRoutines.csproj
	${REINPLACE_CMD} "s|net9\.0|${DOTNET_TFM}|g" \
		${WRKSRC}/src/Jackett.Server/Jackett.Server.csproj
	${REINPLACE_CMD} -E '/PackageReference Include="(Microsoft\.CSharp|Microsoft\.Extensions\.Configuration|System\.Text\.Encoding\.CodePages|System\.Text\.Json)"/d' \
		${WRKSRC}/src/Jackett.Common/Jackett.Common.csproj \
		${WRKSRC}/src/Jackett.Server/Jackett.Server.csproj

do-build:
	cd ${WRKSRC}/src && \
	${DOTNET_CMD} nuget add source ${DISTDIR}/nuget && \
	${DOTNET_CMD} nuget disable source nuget.org && \
	${DOTNET_CMD} restore Jackett.Server -s ${DISTDIR}/nuget --packages ${WRKDIR}/packages && \
	${DOTNET_CMD} publish Jackett.Server ${DOTNET_NOWARN} -f ${DOTNET_TFM} -c Release \
		-r freebsd.${_OSVERSION_MAJOR}-${DOTNET_ARCH} --sc -p:PublishReadyToRun=false -o bin/publish

do-install:
	cd ${WRKSRC}/src/bin/publish && ${COPYTREE_SHARE} . ${STAGEDIR}/${DATADIR} "! -name jackett"
	${INSTALL_PROGRAM} ${WRKSRC}/src/bin/publish/jackett ${STAGEDIR}/${DATADIR}

.include <bsd.port.mk>
