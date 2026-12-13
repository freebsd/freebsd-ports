PORTNAME=	bacon-qr-code
DISTVERSIONPREFIX=	v
DISTVERSION=	3.1.1
CATEGORIES=	graphics
PKGNAMEPREFIX=	${PHP_PKGNAMEPREFIX}

MAINTAINER=	dvl@FreeBSD.org
COMMENT=	QR code generator for PHP
WWW=		https://github.com/Bacon/BaconQrCode

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	${PHP_PKGNAMEPREFIX}dasprid-enum>=1.0.3:devel/php-dasprid-enum@${PHP_FLAVOR}

USES=		php:flavors
USE_GITHUB=	yes
GH_ACCOUNT=	Bacon
GH_PROJECT=	BaconQrCode
USE_PHP=	iconv xmlwriter

NO_ARCH=	yes
NO_BUILD=	yes

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/pear/BaconQrCode
	(cd ${WRKSRC}/src && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/pear/BaconQrCode)

.include <bsd.port.mk>
