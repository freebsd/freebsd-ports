PORTNAME=		hitch
PORTVERSION=		1.8.1
CATEGORIES=		security
MASTER_SITES=		https://www.hitch-tls.org/source/ \
			ZI

MAINTAINER=		zi@FreeBSD.org
COMMENT=		TLS proxy to forward connections to an unencrypted backend
WWW=			https://github.com/varnish/hitch/

LICENSE=		BSD2CLAUSE

BUILD_DEPENDS=		rst2man:textproc/py-docutils@${PY_FLAVOR}
LIB_DEPENDS=		libev.so:devel/libev

USES=			pkgconfig python:build ssl

USERS=			hitch
GROUPS=			hitch

GNU_CONFIGURE=		yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
CONFIGURE_ARGS=		--localstatedir=/var/run
CONFIGURE_ENV=		CRYPTO_CFLAGS="-I${OPENSSLINC}" CRYPTO_LIBS="-L${OPENSSLLIB}" \
			SSL_CFLAGS="-I${OPENSSLINC}" SSL_LIBS="-L${OPENSSLLIB}"
USE_RC_SUBR=		${PORTNAME}
CPPFLAGS+=		-I${LOCALBASE}/include
LDFLAGS+=		-L${LOCALBASE}/lib -lcrypto -lssl
CACHE_DIR?=		/var/cache/hitch
PLIST_SUB=		CACHE_DIR=${CACHE_DIR}
SUB_LIST+=		CACHE_DIR="${CACHE_DIR}"
SUB_FILES=		${PORTNAME}.conf.sample

OPTIONS_DEFINE=		DOCS

post-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/etc ${STAGEDIR}${CACHE_DIR}
	${INSTALL_DATA} ${WRKDIR}/${PORTNAME}.conf.sample ${STAGEDIR}${PREFIX}/etc/

.include <bsd.port.mk>
