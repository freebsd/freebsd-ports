PORTNAME=	mutmut
DISTVERSION=	3.10.0
CATEGORIES=	devel
#MASTER_SITES=	PYPI # no tests
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Mutation testing for Python 3
WWW=		https://mutmut.readthedocs.io/en/latest/ \
		https://github.com/boxed/mutmut

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}uv-build>=0.12.3:devel/py-uv-build@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}click>=8.3.1:devel/py-click@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}coverage>=7.3.0:devel/py-coverage@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}libcst>=1.9.0:devel/py-libcst@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest>=6.2.5:devel/py-pytest@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setproctitle>=1.3.7:devel/py-setproctitle@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}textual>=1.0.0:textproc/py-textual@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}inline-snapshot>=0.32.0:devel/py-inline-snapshot@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mypy>=2.3.1:devel/py-mypy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyrefly>=0.59.1:devel/py-pyrefly@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-asyncio>=1.0.0:devel/py-pytest-asyncio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ruff>=0.16.6:devel/py-ruff@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 concurrent autoplist pytest

USE_GITHUB=	yes
GH_ACCOUNT=	boxed

NO_ARCH=	yes

BINARY_ALIAS=	python=${PYTHON_CMD}

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}
# the removed tests run nested pytest sessions that crash in the pytest-retry plugin
TEST_ARGS=	--disable-plugin-autoload \
		-p pytest_asyncio.plugin \
		--ignore=tests/e2e \
		--ignore=tests/test_mutants_dir.py \
		--deselect tests/workers/test_isolation.py::TestSpawnRunner \
		--deselect tests/test_call_stack_reentrancy.py::test_stats_collection_survives_trampolined_finalizers \
		--deselect tests/test_code_coverage.py::test_excluded_lines_reports_only_the_first_line_of_each_statement

# tests as of 3.10.0: 634 passed, 4 skipped, 12 deselected, 14 warnings

.include <bsd.port.mk>
