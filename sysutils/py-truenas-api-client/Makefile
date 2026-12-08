PORTNAME=	truenas-api-client
DISTVERSIONPREFIX=	TS-
DISTVERSION=	27.0.0
CATEGORIES=	sysutils python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	TrueNAS websocket API client
WWW=		https://github.com/truenas/api_client

LICENSE=	LGPL3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}websocket-client>0:www/py-websocket-client@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}cryptography>0:security/py-cryptography@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	truenas
GH_PROJECT=	api_client
USE_PYTHON=	autoplist concurrent pep517 pytest

# These two need truenas_pyscram, a C extension that is not in the ports tree.
TEST_ARGS=	--ignore=tests/scram/test_compatibility.py \
		--ignore=tests/scram/test_scram_client.py

NO_ARCH=	yes

post-patch:
	@${REINPLACE_CMD} -e 's|^dynamic = \["version"\]|version = "${DISTVERSION}"|' \
		${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
