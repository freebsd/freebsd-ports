PORTNAME=	ploy_ezjail
DISTVERSION=	2.0.0
PORTREVISION=	4
CATEGORIES=	sysutils python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Plugin for ploy to provision FreeBSD jails using ezjail
WWW=		https://github.com/ployground/ploy_ezjail

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

DEPRECATED=	Unusable as sysutils/py-ploy cannot load plugins on Python 3.12
EXPIRATION_DATE=	2027-01-15

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}lazy>0:devel/py-lazy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ploy>=2.0.0:sysutils/py-ploy@${PY_FLAVOR} \
		${PY_SETUPTOOLS}

USES=		python
USE_PYTHON=	autoplist concurrent distutils pytest

NO_ARCH=	yes

.include <bsd.port.mk>
