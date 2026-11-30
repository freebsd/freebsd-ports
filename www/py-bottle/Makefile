PORTNAME=	bottle
PORTVERSION=	0.13.5
CATEGORIES=	www python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	nivit@FreeBSD.org
COMMENT=	Fast and simple WSGI-framework for small web-applications
WWW=		https://bottlepy.org/

LICENSE=	MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=63.1.0_3:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0.48.0:devel/py-wheel@${PY_FLAVOR}

USES=		cpe python

CPE_VENDOR=	bottlepy

USE_PYTHON=	autoplist concurrent pep517
.if make(test)
USE_PYTHON+=	pytest

TEST_ENV=	${MAKE_ENV} \
		PYTEST_DISABLE_PLUGIN_AUTOLOAD=1 \
		PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
.endif

NO_ARCH=	yes

.include <bsd.port.mk>
