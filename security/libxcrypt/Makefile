PORTNAME=	libxcrypt
DISTVERSION=	4.5.2
PORTREVISION=	1
CATEGORIES=	security
MASTER_SITES=	https://github.com/besser82/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Extended crypt library for descrypt, md5crypt, bcrypt, and others
WWW=		https://github.com/besser82/libxcrypt

LICENSE=	LGPL21

USES=		cpe gmake libtool pathfix perl5 tar:xz
USE_PERL5=	build
USE_LDCONFIG=	yes
CPE_VENDOR=	elektrobit

GNU_CONFIGURE=	yes

CFLAGS+=	-Wno-gnu-statement-expression

INSTALL_TARGET=	install-strip
TEST_TARGET=	check

CONFIGURE_ARGS=	--disable-static \
		--disable-xcrypt-compat-files \
		--enable-obsolete-api=no

.include <bsd.port.mk>
