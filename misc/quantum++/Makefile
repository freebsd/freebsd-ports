PORTNAME=	quantum++
DISTVERSIONPREFIX=	v
DISTVERSION=	8.0.1
CATEGORIES=	misc devel

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	C++ header-only general purpose quantum computing library
WWW=		https://github.com/softwareQinc/qpp

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	eigen5>0:math/eigen5
RUN_DEPENDS=	eigen5>0:math/eigen5
TEST_DEPENDS=	googletest>0:devel/googletest

USES=		cmake:testing compiler:c++17-lang localbase:ldflags

USE_GITHUB=	yes
GH_ACCOUNT=	softwareQinc
GH_PROJECT=	qpp

CMAKE_TESTING_ON=	QPP_ENABLE_TESTING
CMAKE_TESTING_TARGET=	unit_tests
CMAKE_TESTING_OFF=	QPP_ENABLE_OPENMP # libomp on aarch64 aborts with "Too many args to microtask"

CXXFLAGS=	-I${LOCALBASE}/include/eigen3

NO_BUILD=	yes
NO_ARCH=	yes

post-test: # run tests
	@${BUILD_WRKSRC}/unit_tests/unit_tests

# tests as of 8.0.1:
# [==========] 740 tests ran (OpenMP disabled).
# [  PASSED  ] 740 tests.

.include <bsd.port.mk>
