PORTNAME=	brother-ptouch-print
DISTVERSION=	1.9
DISTVERSIONPREFIX=	v
PORTEPOCH=	1
PORTREVISION=	3

CATEGORIES=	print

MAINTAINER=	mr@freebsd.org
COMMENT=	Print labels on Brother P-Touch printers
WWW=		https://dominic.familie-radermacher.ch/projekte/ptouch-print/

LICENSE=        GPLv3
LICENSE_FILE=   ${WRKSRC}/COPYING

BUILD_DEPENDS=	git:devel/git
LIB_DEPENDS=	libargp.so:devel/argp-standalone \
		libgd.so:graphics/gd \
		libpng.so:graphics/png

USES=		cmake gettext-tools iconv jpeg pkgconfig

USE_GITHUB=	yes

# Use my mirror for downloading tarball
GH_ACCOUNT=	rmx-it
GH_PROJECT=	ptouch-print
GH_TAGNAME=	${DISTVERSIONFULL}

.include <bsd.port.mk>
