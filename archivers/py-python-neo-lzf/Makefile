PORTNAME=	python-neo-lzf
DISTVERSIONPREFIX=	v
DISTVERSION=	0.3.5
CATEGORIES=	archivers python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python bindings for liblzf
WWW=		https://github.com/FledgeXu/python-neo-lzf

LICENSE=	BSD3CLAUSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pytest>0:devel/py-pytest@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 concurrent autoplist pytest

USE_GITHUB=	yes
GH_ACCOUNT=	FledgeXu
GH_PROJECT=	python-neo-lzf

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_ARGS=	--disable-plugin-autoload \
		test_lzf.py

post-extract:
	@${CP} ${FILESDIR}/test_lzf.py ${WRKSRC}/

# tests as of 0.3.5: 2 passed in 0.00s

.include <bsd.port.mk>
