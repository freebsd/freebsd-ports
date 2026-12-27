PORTNAME=	xdebug
DISTVERSION=	3.5.3
CATEGORIES=	devel pear
PKGNAMEPREFIX=	${PHP_PKGNAMEPREFIX}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Xdebug extension for PHP
WWW=		https://www.xdebug.org/

LICENSE=	PHP30
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		php:zend tar:tgz
USE_GITHUB=	yes
IGNORE_WITH_PHP=	86

CONFIGURE_ARGS=	--enable-xdebug

SUB_FILES=	pkg-message

.include <bsd.port.mk>
