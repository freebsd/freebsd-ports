PORTNAME=	libpagemaker
PORTVERSION=	0.0.5
CATEGORIES=	print graphics devel
MASTER_SITES=	LODEV/${PORTNAME}

MAINTAINER=	office@FreeBSD.org
COMMENT=	Library and tools for parsing Aldus/Adobe PageMaker documents
WWW=		https://wiki.documentfoundation.org/DLP/Libraries/libpagemaker

LICENSE=	MPL20

BUILD_DEPENDS=	${LOCALBASE}/include/boost/cstdint.hpp:devel/boost-libs
LIB_DEPENDS=	librevenge-0.0.so:textproc/librevenge

GNU_CONFIGURE=	yes
USE_LDCONFIG=	yes
USES=		compiler:c++11-lib libtool localbase pathfix pkgconfig tar:xz
INSTALL_TARGET=	install-strip

CONFIGURE_ARGS=	--disable-werror --without-docs

PLIST_SUB=	LIBVERSION=0.0.${PORTVERSION:E}

.include <bsd.port.mk>
