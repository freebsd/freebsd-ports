PORTNAME=	dasprid-enum
DISTVERSION=	1.0.7
CATEGORIES=	devel
PKGNAMEPREFIX=	${PHP_PKGNAMEPREFIX}

MAINTAINER=	dvl@FreeBSD.org
COMMENT=	Strongly typed enums for PHP
WWW=		https://github.com/DASPRiD/Enum

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		php:flavors
USE_GITHUB=	yes
GH_ACCOUNT=	DASPRiD
GH_PROJECT=	Enum

NO_ARCH=	yes
NO_BUILD=	yes

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/pear/DASPRiD/Enum
	(cd ${WRKSRC}/src && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/pear/DASPRiD/Enum)

.include <bsd.port.mk>
