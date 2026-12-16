PORTNAME=	libndp
PORTVERSION=	1.9
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	net

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Neighbor discovery library
WWW=		https://github.com/jpirko/libndp

LICENSE=	LGPL-2.1-only
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		autoreconf cpe libtool

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	jpirko

.include <bsd.port.mk>
