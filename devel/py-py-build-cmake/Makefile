PORTNAME=	py-build-cmake
PORTVERSION=	0.5.1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	py_build_cmake-${PORTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	PEP 517 build backend for Python packages with CMake extensions
WWW=		https://tttapa.github.io/py-build-cmake/ \
		https://github.com/tttapa/py-build-cmake

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${LOCALBASE}/bin/cmake:devel/cmake \
		${PYTHON_PKGNAMEPREFIX}click>=8.1.3:devel/py-click@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}distlib>=0.4.0:devel/py-distlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}lark>=1.1.9:devel/py-lark@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>=23.2:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyproject-metadata>=0.9.1:devel/py-pyproject-metadata@${PY_FLAVOR}
RUN_DEPENDS=	${LOCALBASE}/bin/cmake:devel/cmake \
		${PYTHON_PKGNAMEPREFIX}click>=8.1.3:devel/py-click@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}distlib>=0.4.0:devel/py-distlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}lark>=1.1.9:devel/py-lark@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>=23.2:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyproject-metadata>=0.9.1:devel/py-pyproject-metadata@${PY_FLAVOR}

USES=		python dos2unix
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

.include <bsd.port.mk>
