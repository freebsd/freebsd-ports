PORTNAME=	pytoolconfig
PORTVERSION=	1.4.0
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	rhurlin@FreeBSD.org
COMMENT=	Python Tool Configuration
WWW=		https://pypi.org/project/pytoolconfig/

LICENSE=	LGPL3+
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pdm-backend>=2.3.0:devel/py-pdm-backend@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}packaging>=23.2:devel/py-packaging@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}platformdirs>=3.11.0:devel/py-platformdirs@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydantic2>=2.5.3:devel/py-pydantic2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}sphinx>=7.1.2:textproc/py-sphinx@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tabulate>=0.9.0:devel/py-tabulate@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517 pytest

#TEST_ARGS=	-k "not test_version and not min_py_version"

NO_ARCH=	yes

OPTIONS_DEFINE=		GLOBAL VALIDATION
OPTIONS_DEFAULT=	GLOBAL VALIDATION

GLOBAL_DESC=		Support for global configuration directories
VALIDATION_DESC=	Support for configuration validation via Pydantic

GLOBAL_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}platformdirs>=3.11.0:devel/py-platformdirs@${PY_FLAVOR}
VALIDATION_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pydantic2>=2.5.3:devel/py-pydantic2@${PY_FLAVOR}

.include <bsd.port.mk>
