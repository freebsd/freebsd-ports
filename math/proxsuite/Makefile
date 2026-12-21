PORTNAME=	proxsuite
DISTVERSIONPREFIX=	v
DISTVERSION=	0.8.4
CATEGORIES=	math python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Quadratic Programming Solver for Robotics and beyond
WWW=		https://github.com/Simple-Robotics/proxsuite

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	cereal>0:devel/cereal \
		simde>0:devel/simde
RUN_DEPENDS=	cereal>0:devel/cereal \
		${PYTHON_PKGNAMEPREFIX}numpy>=0,1:math/py-numpy@${PY_FLAVOR} \
		simde>0:devel/simde

USES=		cmake:testing compiler:c++17-lang eigen:3,build,run python:build
USE_GITHUB=	yes
GH_ACCOUNT=	Simple-Robotics
GH_TUPLE=	jrl-umi3218:jrl-cmakemodules:v2.5.0:jrl

CMAKE_ARGS=	-DJRL_CMAKEMODULES_SOURCE_DIR=${WRKSRC_jrl}
CMAKE_OFF=	BUILD_PYTHON_INTERFACE BUILD_TESTING
CMAKE_TESTING_ON=	BUILD_TESTING
CXXFLAGS+=	-Wno-missing-template-arg-list-after-template-kw # https://github.com/Simple-Robotics/proxsuite/issues/381

NO_ARCH=	yes

# tests as of 0.8.4: 100% tests passed, 0 tests failed out of 15

.include <bsd.port.mk>
