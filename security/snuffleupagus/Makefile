PORTNAME=	snuffleupagus
DISTVERSIONPREFIX=	v
DISTVERSION=	0.15.0
CATEGORIES=	security
PKGNAMEPREFIX=	${PHP_PKGNAMEPREFIX}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Security module for PHP
WWW=		https://snuffleupagus.readthedocs.io/

LICENSE=        LGPL-3.0-only PHP-3.01
LICENSE_COMB=   multi
LICENSE_FILE_LGPL-3.0-only=     ${WRKSRC}/../LICENSE
LICENSE_FILE_PHP-3.01=  ${WRKSRC}/../PHP_LICENSE

LIB_DEPENDS=	libpcre2-8.so:devel/pcre2

USES=		cpe localbase:ldflags php:ext
USE_GITHUB=	yes
GH_ACCOUNT=	jvoisin
USE_PHP=	session:build

CPE_VENDOR=	jvoisin

CONFIGURE_ARGS=	--enable-snuffleupagus

TEST_TARGET=	test

WRKSRC_SUBDIR=	src

.include <bsd.port.mk>
