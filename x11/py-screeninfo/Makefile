PORTNAME=	screeninfo
DISTVERSION=	0.9.0
CATEGORIES=	x11
MASTER_SITES=	PYPI # no tests on PYPI, but GitHub tarball doesn't bui;d
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Fetch location and size of physical screens
WWW=		https://github.com/rr-/screeninfo

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}uv-build>=0.13.7:devel/py-uv-build@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}/tests

.include <bsd.port.mk>
