PORTNAME=	libcelero
DISTVERSIONPREFIX=	v
DISTVERSION=	2.11.1
CATEGORIES=	benchmarks

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	C++ benchmark authoring library/framework
WWW=		https://github.com/DigitalInBlue/Celero

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/license.txt

BUILD_DEPENDS=	${LOCALBASE}/include/sys/sysinfo.h:devel/libsysinfo
LIB_DEPENDS=	libsysinfo.so:devel/libsysinfo
TEST_DEPENDS=	googletest>0:devel/googletest

USES=		cmake compiler:c++14-lang localbase:ldflags
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	DigitalInBlue
GH_PROJECT=	Celero

LDFLAGS+=	-lsysinfo

do-test:
	@cd ${BUILD_WRKSRC} && \
		${SETENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} -DCELERO_ENABLE_TESTS:BOOL=ON ${CMAKE_SOURCE_PATH} && \
		${SETENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${ALL_TARGET} && \
		${BUILD_WRKSRC}/celero-test

# tests as of 2.11.1:
# [==========] 67 tests from 14 test suites ran. (667 ms total)
# [  PASSED  ] 65 tests.
# [  FAILED  ] 2 tests, listed below:
# [  FAILED  ] Memory.Report
# [  FAILED  ] Memory.ForceAllocateVirtual

.include <bsd.port.mk>
