PORTNAME=	libomemo
DISTVERSIONPREFIX=	v
DISTVERSION=	0.8.2
CATEGORIES=	security

MAINTAINER=	michael.a.oshin@panafricanssi.org
COMMENT=	Implements OMEMO in C
WWW=		https://github.com/gkdr/libomemo

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libgcrypt.so:security/libgcrypt \
		libgpg-error.so:security/libgpg-error \
		libmxml.so:textproc/mxml
TEST_DEPENDS=	${LOCALBASE}/include/cmocka.h:sysutils/cmocka

USES=		gmake gnome pkgconfig sqlite
USE_GITHUB=	yes
GH_ACCOUNT=	gkdr
USE_GNOME=	glib20
USE_LDCONFIG=	yes

MAKE_ARGS=	PREFIX=${PREFIX}
TEST_TARGET=	test
LDFLAGS+=	-L${LOCALBASE}/lib

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libomemo.so.${DISTVERSION}

.include <bsd.port.mk>
