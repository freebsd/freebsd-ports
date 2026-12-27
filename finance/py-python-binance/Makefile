PORTNAME=	python-binance
DISTVERSION=	1.0.38
CATEGORIES=	finance python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	python_binance-${DISTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Binance REST API python implementation
WWW=		https://python-binance.readthedocs.io/en/latest/ \
		https://github.com/sammchardy/python-binance

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiohttp>0:www/py-aiohttp@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}dateparser>0:devel/py-dateparser@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}orjson>0:devel/py-orjson@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pycryptodome>0:security/py-pycryptodome@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}requests>0:www/py-requests@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}six>0:devel/py-six@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}websockets>0:devel/py-websockets@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}requests-mock>0:www/py-requests-mock@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}aioresponses>0:www/py-aioresponses@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}/tests
# the sdist lacks conftest.py defining fixtures, and most tests need the Binance API access, only the self-contained tests are run
TEST_ARGS=	test_cryptography.py test_depth_cache.py test_error_propagation.py \
		test_futures.py test_historical_klines.py test_init.py \
		test_keepalive_reconnect.py test_reconnecting_websocket.py \
		test_region_exception.py test_streams_options.py \
		test_verbose_mode.py test_websocket_verbose.py \
		test_ws_urls_integration.py

NO_ARCH=	yes

# tests as of 1.0.38: 104 passed, 10 skipped, 6 warnings in 34.56s

.include <bsd.port.mk>
