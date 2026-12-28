PORTNAME=	openmvs
DISTVERSIONPREFIX=	v
DISTVERSION=	2.4.0
PORTREVISION=	1
CATEGORIES=	graphics

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Open Multi-View Stereo reconstruction library
WWW=		https://github.com/cdcseacave/openMVS

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	cgal>0:math/cgal \
		nanoflann>0:math/nanoflann \
		${LOCALBASE}/include/sys/sysinfo.h:devel/libsysinfo \
		vcglib>0:devel/vcglib
LIB_DEPENDS=	libboost_thread.so:devel/boost-libs \
		libceres.so:math/ceres-solver \
		libgflags.so:devel/gflags \
		libglog.so:devel/glog \
		libgmp.so:math/gmp \
		libjxl.so:graphics/libjxl \
		libmpfr.so:math/mpfr \
		libopencv_core.so:graphics/opencv \
		libpng16.so:graphics/png \
		libtiff.so:graphics/tiff \
		${PY_BOOST} \
		libpython${PYTHON_VER}${PYTHON_ABIVER}.so:lang/python${PYTHON_SUFFIX}

USES=		cmake:testing compiler:c++17-lang eigen:3 jpeg localbase:ldflags python

USE_GITHUB=	yes
GH_ACCOUNT=	cdcseacave
GH_PROJECT=	openMVS

CMAKE_ON=	BUILD_SHARED_LIBS OpenMVS_USE_CERES
CMAKE_OFF=	OpenMVS_BUILD_TOOLS # tools can't be built because of https://github.com/cdcseacave/openMVS/issues/846
CMAKE_OFF+=	OpenMVS_ENABLE_TESTS
CMAKE_ARGS=	-DVCG_ROOT=${LOCALBASE}/include/vcglib
CMAKE_TESTING_ON=	OpenMVS_ENABLE_TESTS # tests fail to configure, see https://github.com/cdcseacave/openMVS/issues/911
CMAKE_ARGS+=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility, see https://github.com/cdcseacave/openMVS/issues/1312
CXXFLAGS+=	-DSTATS=stat -DFSTAT=fstat # off_t is 64-bit, there is no stat64
CXXFLAGS+=	-I${PYTHON_INCLUDEDIR} # for boost.python

.include <bsd.port.options.mk>

.if ${ARCH} != amd64 && ${ARCH} != i386
CMAKE_ARGS+=	-DOpenMVS_USE_SSE:BOOL=OFF
.endif

.include <bsd.port.mk>
