PORTNAME=	yara-python-dex
PORTVERSION=	1.1.0
CATEGORIES=	security python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Prebuilt dex-enabled yara-python wheels
WWW=		https://github.com/MobSF/yara-python-dex

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS}	\
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}

USE_GITHUB=	yes
GH_ACCOUNT=	MobSF VirusTotal:yp VirusTotal:yp2
GH_PROJECT=	yara-python:yp yara:yp2
GH_TAGNAME=	188cb6e85137f715fef563f61c6b4f21ad026562:yp	\
		ed1a1a430c64cf908b61a5fadc3958866a840bc6:yp2
GH_SUBDIR=	yara-python:yp yara-python/yara:yp2

CONFLICTS_INSTALL=	${PYTHON_PKGNAMEPREFIX}yara

USES=		pytest python ssl
USE_PYTHON=	autoplist pep517

.if !defined(WITH_DEBUG)
LDFLAGS+=	-s
.endif

.include <bsd.port.mk>
