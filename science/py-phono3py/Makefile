PORTNAME=	phono3py
DISTVERSION=	4.14.0
CATEGORIES=	science python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Software to calculate phonon-phonon interaction and related properties
WWW=		https://phonopy.github.io/phono3py/ \
		https://github.com/phonopy/phono3py

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>0:devel/py-setuptools-scm@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}phonopy>=4.14.0:science/py-phonopy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}phonors>=0.9.0:science/py-phonors@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_ARGS=	--disable-plugin-autoload
TEST_WRKSRC=	${WRKSRC}/test
PYTEST_BROKEN_TESTS=	test_reciprocal_to_normal_vs_c

NO_ARCH=	yes

# tests as of 4.10.0: 533 passed, 11 skipped, 1 deselected, 27 warnings in 186.32s (0:03:06)

.include <bsd.port.mk>
