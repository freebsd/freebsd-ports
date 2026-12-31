PORTNAME=	bstring
DISTVERSION=	1.1.1
PORTREVISION=	1
CATEGORIES=	devel
MASTER_SITES=	https://github.com/msteinert/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	mce@FreeBSD.org
COMMENT=	Improved string processing functionality for the C language
WWW=		https://mike.steinert.ca/bstring/

LICENSE=	BSD3CLAUSE GPLv2
LICENSE_COMB=	dual
LICENSE_FILE_BSD3CLAUSE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	checkmk:devel/check

USES=		meson pkgconfig tar:xz
USE_LDCONFIG=	yes

MESON_ARGS=	-Denable-tests=true

TEST_TARGET=	test

PLIST_SUB=	DISTVERSION=${DISTVERSION}

.include <bsd.port.mk>
