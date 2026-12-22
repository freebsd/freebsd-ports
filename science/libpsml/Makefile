PORTNAME=	libpsml
DISTVERSION=	2.1.1
CATEGORIES=	science # quantum-chemistry

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Library to handle pseudopotentials in PSML format
WWW=		https://gitlab.com/siesta-project/libraries/libpsml

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libxmlf90.so:textproc/xmlf90

USES=		cmake fortran
USE_LDCONFIG=	yes

USE_GITLAB=	yes
GL_ACCOUNT=	siesta-project/libraries

CMAKE_ON=	BUILD_SHARED_LIBS

.include <bsd.port.mk>
