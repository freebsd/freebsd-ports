PORTNAME=	librelp
PORTVERSION=	1.15.0
DISTVERSIONPREFIX=	v
CATEGORIES=	devel

MAINTAINER=	matthew@FreeBSD.org
COMMENT=	Reliable event logging protocol library
WWW=		https://www.rsyslog.com/librelp/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/COPYING.ASL20

USES=		autoreconf cpe libtool pathfix pkgconfig
CPE_VENDOR=	rsyslog
USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes
INSTALL_TARGET=	install-strip

USE_GITHUB=	yes
GH_ACCOUNT=	rsyslog

OPTIONS_MULTI=			SSLLIB
OPTIONS_MULTI_SSLLIB=		GNUTLS OPENSSL
OPTIONS_DEFAULT=		GNUTLS OPENSSL

GNUTLS_LIB_DEPENDS=		libgnutls.so:security/gnutls
GNUTLS_CONFIGURE_ENABLE=	tls

OPENSSL_USES=			ssl
OPENSSL_CONFIGURE_ENABLE=	tls-openssl
OPENSSL_CONFIGURE_ENV=		OPENSSL_LIBS="-L${OPENSSLLIB} -lssl -lcrypto" \
				OPENSSL_CFLAGS="-I ${OPENSSLINC}"

PLIST_FILES=	include/${PORTNAME}.h \
		lib/${PORTNAME}.a \
		lib/${PORTNAME}.so \
		lib/${PORTNAME}.so.0 \
		lib/${PORTNAME}.so.0.6.0 \
		libdata/pkgconfig/relp.pc

.include <bsd.port.mk>
