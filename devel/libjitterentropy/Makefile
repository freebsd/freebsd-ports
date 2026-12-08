PORTNAME=	libjitterentropy
DISTVERSIONPREFIX=	v
DISTVERSION=	3.7.0
CATEGORIES=	devel

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Hardware RNG based on CPU timing jitter
WWW=		https://www.chronox.de/jent/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE.bsd

USES=		cpe gmake
USE_GITHUB=	yes
CPE_VENDOR=	elektrobit
GH_ACCOUNT=	smuellerDD
GH_PROJECT=	jitterentropy-library
USE_LDCONFIG=	yes

INSTALL_TARGET=	install install-static

PLIST_SUB=	PORTVERSION=${PORTVERSION} PORTVERSION_MAJOR=${PORTVERSION:C/\..*//}

.include <bsd.port.mk>
