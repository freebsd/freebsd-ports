PORTNAME=	hpilo
DISTVERSION=	4.4.3
PORTREVISION=	1
CATEGORIES=	sysutils python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Python cli to interact with HP iLO management interface
WWW=		https://github.com/seveas/python-hpilo

LICENSE=	Apache-2.0 GPL-3.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/COPYING

USES=	python
USE_GITHUB=	yes
GH_ACCOUNT=	seveas
GH_PROJECT=	python-hpilo
USE_PYTHON=	autoplist concurrent distutils

NO_ARCH=	yes

.include <bsd.port.mk>
