PORTNAME=	madness
DISTVERSION=	2026.12.14 # upstream didn't make any releases for 11 years but keep making commits, so use the date for now (other distros do the same)
CATEGORIES=	science

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Multiresolution adaptive numeric environment for scientific simulation
WWW=		https://github.com/m-a-d-n-e-s-s/madness

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

BROKEN_i386=	compilation fails: constexpr variable 'range_size' must be initialized by a constant expression

BUILD_DEPENDS=	nlohmann-json>0:devel/nlohmann-json \
		libsysinfo>0:devel/libsysinfo
LIB_DEPENDS=	libblas.so:math/blas \
		liblapack.so:math/lapack \
		libmctc-lib.so:science/mctc-lib \
		libmpi.so:net/mpich \
		libs-dftd3.so:science/simple-dftd3 \
		libxc.so:science/libxc
TEST_DEPENDS=	googletest>0:devel/googletest

USES=		cmake:testing compiler:c++20-lang fortran localbase:ldflags python:build

USE_GITHUB=	yes
GH_ACCOUNT=	m-a-d-n-e-s-s
GH_TAGNAME=	024b0b0457d20244e26f5b09aad0025544ff15fa

CMAKE_ARGS=	-DLAPACK_LIBRARIES:STRING="-L${LOCALBASE}/lib -llapack -lblas -L${LOCALBASE}/lib/gcc${GCC_DEFAULT} -lgcc_s" -DPYTHON_EXECUTABLE=${PYTHON_CMD}
CMAKE_OFF=	BUILD_TESTING BUILD_SHARED_LIBS ENABLE_LIBXSMM
CMAKE_TESTING_ON=	BUILD_TESTING
CMAKE_TESTING_JOBS=	1
TEST_ENV=	${MAKE_ENV} MAD_NUM_THREADS=2

OPTIONS_DEFINE=		TBB
#OPTIONS_DEFAULT=	TBB # oneTBB support needs to be fixed: https://github.com/m-a-d-n-e-s-s/madness/issues/366

TBB_DESC=		Enables use of Intel Thread Building Blocks
TBB_CMAKE_BOOL=		ENABLE_TBB
TBB_LIB_DEPENDS=	libtbb.so:devel/tbb

do-test:
	@cd ${BUILD_WRKSRC} && \
		${SETENVI} ${WRK_ENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} -DBUILD_TESTING:BOOL=ON ${CMAKE_SOURCE_PATH} && \
		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${TEST_ENV} ${MAKE_CMD} ${MAKE_ARGS} test_hello test_atomicint testsuite && \
		${SETENVI} ${WRK_ENV} ${TEST_ENV} CTEST_PARALLEL_LEVEL=${CMAKE_TESTING_JOBS} ${MAKE_CMD} ${MAKE_ARGS} test ARGS="-R 'test_hello|test_atomicint|testsuite'"

# tests as of 2026.12.14: 100% tests passed, 0 tests failed out of 3

.include <bsd.port.mk>
