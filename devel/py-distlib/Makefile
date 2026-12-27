PORTNAME=	distlib
DISTVERSION=	0.4.5
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Low-level components of distutils2 and higher-level APIs
WWW=		https://github.com/pypa/distlib

LICENSE=	PSFL
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest # few tests fail intermittently, see https://github.com/pypa/distlib/issues/205

NO_ARCH=	yes

TEST_ENV=	HOME=${WRKDIR} PYTHONHASHSEED=0 SKIP_EXT_PACKAGE_DATA=1 SKIP_ONLINE=1 # PYTHONHASHSEED=0 is needed for tests to succeed, SKIP_EXT_PACKAGE_DATA skips the test that needs network

# tests as of 0.4.5: 291 passed, 36 skipped, 8 warnings in 24.14s

.include <bsd.port.mk>
