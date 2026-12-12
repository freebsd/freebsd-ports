PORTNAME=	dotnet-host
DISTVERSION=	10.0.16
CATEGORIES=	lang devel
DIST_SUBDIR=	dotnet

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Host runtime binary for the .NET platform
WWW=		https://dot.net

LICENSE=	MIT

NOT_FOR_ARCHS=		i386
NOT_FOR_ARCHS_REASON=	eng/native/functions.cmake:7: 'i386' is an unsupported architecture.

BUILD_DEPENDS=	bash:shells/bash

USES=		cmake:indirect llvm:noexport

USE_GITHUB=	yes
GH_ACCOUNT=	dotnet
GH_PROJECT=	dotnet
GH_TAGNAME=	v10.0.116

DATADIR=	${PREFIX}/share/dotnet

WRKSRC_SUBDIR=	src/runtime

PLIST_FILES=	bin/dotnet \
		share/dotnet/LICENSE.TXT \
		share/dotnet/THIRD-PARTY-NOTICES.TXT \
		share/dotnet/dotnet \
		share/dotnet/host/fxr/${DISTVERSION}/libhostfxr.so

DOTNET_ARCH=	${ARCH:S|amd64|x64|:C|aarch64|arm64|:S|powerpc64le|ppc64le|}

.if defined(WITH_DEBUG)
BUILD_TYPE=	Debug
.else
BUILD_TYPE=	Release
.endif

post-patch:
	# The standalone CoreHost build uses the placeholder version header.
	${REINPLACE_CMD} \
		-e 's/^#define RuntimeProductMajorVersion 0$$/#define RuntimeProductMajorVersion ${DISTVERSION:R:R}/' \
		-e 's/^#define RuntimeProductMinorVersion 0$$/#define RuntimeProductMinorVersion ${DISTVERSION:R:E}/' \
		-e 's/^#define RuntimeProductPatchVersion 0$$/#define RuntimeProductPatchVersion ${DISTVERSION:E}/' \
		-e 's/^#define RuntimeProductVersion 0\.0\.0-dev$$/#define RuntimeProductVersion ${DISTVERSION}/' \
		${WRKSRC}/eng/native/version/runtime_version.h

do-build:
	cd ${WRKSRC} && ${SETENVI} ${MAKE_ENV} src/native/corehost/build.sh -ci -c ${BUILD_TYPE}

post-build:
	${ELFCTL} -e +noaslr ${WRKSRC}/artifacts/bin/freebsd-${DOTNET_ARCH}.${BUILD_TYPE}/corehost/dotnet

do-install:
	${MKDIR} ${STAGEDIR}${DATADIR}/host/fxr/${DISTVERSION}
	${INSTALL_PROGRAM} ${WRKSRC}/artifacts/bin/freebsd-${DOTNET_ARCH}.${BUILD_TYPE}/corehost/dotnet \
		${STAGEDIR}${DATADIR}/
	${INSTALL_LIB} ${WRKSRC}/artifacts/bin/freebsd-${DOTNET_ARCH}.${BUILD_TYPE}/corehost/libhostfxr.so \
		${STAGEDIR}${DATADIR}/host/fxr/${DISTVERSION}
	${INSTALL_DATA} ${WRKSRC}/LICENSE.TXT ${WRKSRC}/THIRD-PARTY-NOTICES.TXT \
		${STAGEDIR}${DATADIR}
	${RLN} ${STAGEDIR}${DATADIR}/dotnet ${STAGEDIR}${PREFIX}/bin/dotnet

.include <bsd.port.mk>
