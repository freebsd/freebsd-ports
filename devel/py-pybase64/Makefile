PORTNAME=	pybase64
DISTVERSION=	1.5.3
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Fast Base64 encoding/decoding using libbase64
WWW=		https://github.com/mayeut/pybase64

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}scikit-build-core>=1:devel/py-scikit-build-core@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}packaging>=26.0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}typing-extensions>=4.6:devel/py-typing-extensions@${PY_FLAVOR}

USES=		cmake:indirect ninja:build python
USE_PYTHON=	autoplist pep517 pytest

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}:${WRKSRC}/src
TEST_WRKSRC=	${WRKSRC}
TEST_ARGS=	--disable-plugin-autoload

# tests as of 1.5.3: 6351 passed, 18 skipped in 2.64s

.include <bsd.port.mk>
