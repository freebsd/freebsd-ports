PORTNAME=	custodian
DISTVERSIONPREFIX=	v
DISTVERSION=	2026.11.30
CATEGORIES=	devel python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Simple JIT job management framework in Python
WWW=		https://github.com/materialsproject/custodian

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>=8:devel/py-setuptools-scm@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}monty>=2026.7.16:devel/py-monty@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}psutil>0:sysutils/py-psutil@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ruamel.yaml>=0.15.6:devel/py-ruamel.yaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}sentry-sdk>=0.8.0:devel/py-sentry-sdk@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pymatgen>=2026.9.24:science/py-pymatgen@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-cov>=6.0.0:devel/py-pytest-cov@${PY_FLAVOR} # from pyproject.toml dependency-groups

USES=		python
USE_PYTHON=	pep517 autoplist pytest
USE_GITHUB=	yes # the sdist has no tests
GH_ACCOUNT=	materialsproject

TEST_ARGS=	--disable-plugin-autoload \
		--deselect=tests/vasp/test_jobs.py::TestVaspNEBJobExtended::test_setup_auto_continue_readonly_stopcar # fails when run as root
MAKE_ENV=	SETUPTOOLS_SCM_PRETEND_VERSION=${PORTVERSION}
TEST_ENV=	${MAKE_ENV} MPLBACKEND=Agg PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}

NO_ARCH=	yes

# tests as of 2026.11.30: 886 passed, 3 skipped, 1 deselected, 681 warnings in 131.08s

.include <bsd.port.mk>
