PORTNAME=	brother-ptouch-print
DISTVERSION=	${GIT_SRC_DATE}
CATEGORIES=	print

MAINTAINER=	mr@freebsd.org
COMMENT=	Print labels on Brother P-Touch printers
WWW=		https://github.com/cdplayer/ptouch-print-1

LICENSE=        GPLv3
LICENSE_FILE=   ${WRKSRC}/COPYING

LIB_DEPENDS=	libgd.so:graphics/gd

USES=		autoreconf iconv libtool localbase:ldflags pkgconfig
USE_LDCONFIG=	yes
LIBS+=          ${ICONV_LIB} -lintl
# USE_GNOME=	intltool

GNU_CONFIGURE=	yes

USE_GITHUB=	yes

GH_ACCOUNT=	cdplayer
GH_PROJECT=	ptouch-print-1
GH_TAGNAME=	${GIT_SRC_HASH}

.include "Makefile.git_rev"

.include <bsd.port.mk>
