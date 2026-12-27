PORTNAME=	minimongo
PORTVERSION=	0.2.7
PORTREVISION=	3
CATEGORIES=	devel python
MASTER_SITES=	PYPI \
		http://files.derzinn.de/
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	mail@derzinn.de
COMMENT=	Minimal database Model management for MongoDB
WWW=		https://github.com/slacy/minimongo

DEPRECATED=	Python 2 code and incompatible with pymongo 4, dead upstream
EXPIRATION_DATE=	2027-02-28
BROKEN=		python 2 syntax, and uses pymongo APIs removed in pymongo 4

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pymongo>=1.9:databases/py-pymongo@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist distutils

.include <bsd.port.mk>
