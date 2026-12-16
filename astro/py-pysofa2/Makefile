PORTNAME=	pysofa2
DISTVERSION=	23.10.11.2
CATEGORIES=	astro devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python binding for SOFA, the fundamental astronomy library
WWW=		https://github.com/duncaneddy/pysofa2

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${LOCALBASE}/bin/cmake:devel/cmake \
		${PYTHON_PKGNAMEPREFIX}py-build-cmake>=0.5.1:devel/py-py-build-cmake@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist

.include <bsd.port.mk>
