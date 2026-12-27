PORTNAME=	numpy-groupies
DISTVERSION=	0.17.0
CATEGORIES=	math python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	${PORTNAME:S/-/_/}-${DISTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Optimised tools for group-indexing operations: aggregated sum and more
WWW=		https://github.com/ml31415/numpy-groupies

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>0:devel/py-setuptools-scm@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numba>0:devel/py-numba@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pandas>0:math/py-pandas@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-xdist>0:devel/py-pytest-xdist@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
# numpy mode backend does not keep the sign of the first zero on aarch64.
# Benchmarks and the skipna test need pandas 3.
TEST_ARGS=	--disable-plugin-autoload -p xdist \
		--ignore=numpy_groupies/tests/test_benchmarks.py \
		--deselect numpy_groupies/tests/test_pandas_flavor.py::test_groupby_poisons_without_skipna \
		--deselect 'numpy_groupies/tests/test_mode.py::test_sign_of_zero_is_sign_of_first_one[numpy-plus-first]'

# tests as of 0.17.0: 9372 passed, 888 skipped, 409 deselected, 1 xfailed

.include <bsd.port.mk>
