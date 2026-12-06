PORTNAME=	electrum-ecc
DISTVERSION=	0.0.8
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	${PORTNAME:S/-/_/}-${DISTVERSIONPREFIX}${DISTVERSION}${DISTVERSIONSUFFIX}

MAINTAINER=	yudikur245@gmail.com
COMMENT=	Pure python ctypes wrapper for libsecp256k1
WWW=		https://pypi.org/project/electrum-ecc/ \
		https://github.com/spesmilo/electrum-ecc

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
TEST_DEPENDS=	secp256k1>0:math/secp256k1

USES=		python
USE_PYTHON=	autoplist pep517 unittest

post-extract:
	@${RM} ${WRKSRC}/setup.py

do-test:
	@cd ${WRKSRC} && ${SETENV} ${TEST_ENV} ${PYTHON_CMD} -m unittest discover -s tests -v

.include <bsd.port.mk>
