PORTNAME=	unshield
PORTVERSION=	1.7.0
CATEGORIES=	archivers

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Extract data from InstallShield CAB files
WWW=		https://github.com/twogood/unshield

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake cpe ssl

CMAKE_OFF=	BUILD_STATIC \
		USE_OUR_OWN_MD5
USE_LDCONFIG=	yes

PLIST_SUB=	PORTVERSION=${PORTVERSION}

CPE_VENDOR=	unshield_project

USE_GITHUB=	yes
GH_ACCOUNT=	twogood

.include <bsd.port.mk>
