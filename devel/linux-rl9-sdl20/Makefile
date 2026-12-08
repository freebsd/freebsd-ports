PORTNAME=	sdl20
PORTVERSION=	2.26.0
DISTVERSIONSUFFIX=	-1.el9
CATEGORIES=	devel linux
DISTNAME=	SDL2-${DISTVERSIONFULL}

MAINTAINER=	emulation@FreeBSD.org
COMMENT=	Cross-platform multi-media development API (Rocky Linux ${LINUX_DIST_VER})
WWW=		https://www.libsdl.org/

LICENSE=	ZLIB

USES=		cpe linux:rl9
USE_LDCONFIG=	yes
USE_LINUX=	xorglibs
USE_LINUX_RPM=	yes
CPE_VENDOR=	libsdl
CPE_PRODUCT=	simple_directmedia_layer
CPE_TARGET_SW=	linux
WANT_LINUX32=	yes

CONFLICTS=	linux-c7-${PORTNAME}
DESCR=		${PORTSDIR}/${PKGCATEGORY}/${PORTNAME}/pkg-descr
DOCSDIR=	${PREFIX}/usr/share/doc/SDL2

OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
