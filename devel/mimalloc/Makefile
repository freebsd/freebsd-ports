PORTNAME=	mimalloc
DISTVERSIONPREFIX=	v
DISTVERSION=	3.7.3
PORTREVISION=	1
CATEGORIES=	devel
MASTER_SITES=	https://github.com/microsoft/${PORTNAME}/releases/download/${DISTVERSIONFULL}/
DISTNAME=	${PORTNAME}-${DISTVERSIONFULL}-source

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	General-purpose allocator with excellent performance characteristics
WWW=		https://github.com/microsoft/mimalloc

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake:testing compiler:c++17-lang pathfix
USE_LDCONFIG=	yes

CMAKE_ON=	MI_INSTALL_TOPLEVEL
CMAKE_OFF=	MI_BUILD_OBJECT MI_BUILD_TESTS

CMAKE_TESTING_ON=	MI_BUILD_TESTS

OPTIONS_DEFINE=		PAGEMAP
OPTIONS_DEFAULT=	PAGEMAP

PAGEMAP_DESC=		Look up pages in free(), allowing arenas off 256 MiB bounds
PAGEMAP_CMAKE_ON=	-DMI_FREE_USE_PAGEMAP=ON

EXTRACT_AFTER_ARGS=	--strip-components 1 --no-same-permission \
			--no-same-owner

# ci pipeline creates transient tags
PORTSCOUT=	ignore:1

NO_WRKSUBDIR=	yes

PLIST_SUB=	MIMALLOC_LIBVER=${DISTVERSION:R}

.include <bsd.port.mk>
