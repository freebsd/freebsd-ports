PORTNAME=	technical
DISTVERSION=	1.8.0
CATEGORIES=	finance python
#MASTER_SITES=	PYPI # no test data
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Various indicators developed or collected for the Freqtrade
WWW=		https://github.com/freqtrade/technical

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pandas>=3.0:math/py-pandas@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ta-lib>=0.8.0:finance/py-ta-lib@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pip-audit>0:devel/py-pip-audit@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-cov>0:devel/py-pytest-cov@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-mock>0:devel/py-pytest-mock@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-random-order>0:devel/py-pytest-random-order@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}syrupy>0:devel/py-syrupy@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

USE_GITHUB=	yes
GH_ACCOUNT=	freqtrade

NO_ARCH=	yes

TEST_ARGS=	--deselect='tests/test_indicators_generic.py::test_indicators_generic_interface[TKE-tuple]' \
		--deselect='tests/qtpylib/test_qtpylib_generic.py::test_qtpylib_indicators_generic_interface[cci-df]' \
		--deselect=tests/test_pip_audit.py # numeric mismatches with ta-lib 0.8; pip-audit needs network

# tests as of 1.8.0: 103 passed, 4 deselected

.include <bsd.port.mk>
