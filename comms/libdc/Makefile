PORTNAME=	libdc
DISTVERSION=	6.0.5854
CATEGORIES=	comms

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Subsurface version of libdivecomputer
WWW=		https://www.libdivecomputer.org/

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libmtp.so:multimedia/libmtp

USES=		autoreconf gmake libtool pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	subsurface
GH_TAGNAME=	dbf9fc7e512dbba981a613bd277c12b40ad4ae48
USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share

CONFIGURE_ARGS=	--without-bluez \
		--without-hidapi
TEST_TARGET=	check

DOCSDIR=	${PREFIX}/share/doc/libdivecomputer

OPTIONS_DEFINE=		DOCS
DOCS_MAKE_ARGS_OFF=	doc_DATA=

.include <bsd.port.mk>
