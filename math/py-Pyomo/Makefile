PORTNAME=	Pyomo
DISTVERSION=	6.11.0
CATEGORIES=	math python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python Optimization Modeling Objects
WWW=		https://github.com/Pyomo/pyomo \
		https://www.pyomo.org/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE.md

LIB_DEPENDS=	libCbc.so:math/cbc # this library is loaded dynamically
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}ply>0:devel/py-ply@${PY_FLAVOR} \
		glpsol:math/glpk
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}coverage>0:devel/py-coverage@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}parameterized>0:devel/py-parameterized@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pybind11>0:devel/py-pybind11@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-parallel>0:devel/py-pytest-parallel@${PY_FLAVOR}
TEST_DEPENDS+=	${PYTHON_PKGNAMEPREFIX}docplex>0:math/py-docplex@${PY_FLAVOR} \
		casadi>0:math/casadi \
		ipopt:math/ipopt

USES=		python
USE_PYTHON=	distutils cython concurrent autoplist pytest # tests fail to run, see https://github.com/Pyomo/pyomo/issues/3424

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
# disable failing tests, see https://github.com/Pyomo/pyomo/issues/3999
TEST_ARGS=	--ignore=pyomo/contrib/sensitivity_toolbox/tests/test_sens.py \
		--ignore=pyomo/contrib/doe/tests \
		--ignore=examples/pyomobook/test_book_examples.py \
		--ignore=pyomo/contrib/parmest/tests \
		--ignore=doc/OnlineDocs/tests/test_examples.py \
		--ignore=pyomo/contrib/pyros/tests/test_grcs.py \
		--ignore=pyomo/environ/tests/test_environ.py \
		--ignore=pyomo/common/tests/test_tee.py \
		--ignore=pyomo/common/tests/test_log.py \
		--ignore=pyomo/common/tests/test_deprecated.py \
		--ignore=pyomo/core/tests/examples/test_pyomo.py \
		--ignore=pyomo/contrib/cspline_external/test/test_parameter_calculation.py \
		--ignore=pyomo/contrib/solver/tests/solvers/test_ipopt.py \
		--ignore=pyomo/dae/tests/test_colloc.py \
		--ignore=pyomo/contrib/multistart/tests/test_multi.py \
		--deselect pyomo/core/tests/unit/test_block.py::TestBlock::test_custom_block_default_rule_options \
		--deselect pyomo/contrib/solver/tests/solvers/test_highs.py::TestWarmStart \
		--deselect pyomo/contrib/appsi/solvers/tests/test_highs_persistent.py::TestBugs::test_partial_warm_start \
		--deselect pyomo/contrib/appsi/solvers/tests/test_highs_persistent.py::TestBugs::test_warm_start

USE_GITHUB=	yes
GH_PROJECT=	pyomo

NO_ARCH=	yes

BINARY_ALIAS=	python=${PYTHON_CMD} # for tests

# tests as of 6.11.0: 9505 passed, 7114 skipped, 1767 deselected, 25 xfailed, 14 warnings

.include <bsd.port.mk>
