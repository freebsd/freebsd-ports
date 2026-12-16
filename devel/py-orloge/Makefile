PORTNAME=	orloge
DISTVERSIONPREFIX=	v.
DISTVERSION=	1.1.3
CATEGORIES=	devel python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	OR log extractor
WWW=		https://github.com/pchtsp/orloge

LICENSE=	MIT

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}cpsat-logutils>=1.0.0:devel/py-cpsat-logutils@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

USE_GITHUB=	yes
GH_ACCOUNT=	pchtsp

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR} SETUPTOOLS_SCM_PRETEND_VERSION=${DISTVERSION}

# tests as of 1.1.3: 20 passed, 471 subtests passed in 2.10s

.include <bsd.port.mk>
