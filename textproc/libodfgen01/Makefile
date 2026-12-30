PORTNAME=	libodfgen
PORTVERSION=	0.1.9
CATEGORIES=	textproc
MASTER_SITES=	SF/libwpd/${PORTNAME}/${PORTNAME}-${PORTVERSION}
PKGNAMESUFFIX=	01

MAINTAINER=	office@FreeBSD.org
COMMENT=	Library for generating documents in Open Document Format (ODF)
WWW=		https://sourceforge.net/p/libwpd/wiki/libodfgen

LICENSE=	LGPL21 MPL20
LICENSE_COMB=	dual

LIB_DEPENDS=	librevenge-0.0.so:textproc/librevenge

CONFIGURE_ARGS=	--disable-werror --without-docs

GNU_CONFIGURE=	yes
USES=		compiler:c++11-lib gnome libtool localbase pathfix pkgconfig tar:xz
USE_GNOME=	libxml2
USE_LDCONFIG=	yes
INSTALL_TARGET=	install-strip

PLIST_SUB=	LIBVERSION=1.0.${PORTVERSION:E}

.include <bsd.port.mk>
