PORTNAME=	compute-runtime
DISTVERSION=	26.44.40734.8
PORTREVISION=	1
CATEGORIES=	lang
PKGNAMEPREFIX=	intel-
PKGNAMESUFFIX=	-${FLAVOR}

MAINTAINER=	ahze@FreeBSD.org
COMMENT=	OpenCL and Level Zero implementation for Intel GPUs (Gen12+)
WWW=		https://github.com/intel/compute-runtime

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	only Intel GPUs on x86 are supported

LIB_DEPENDS=	libigc.so:devel/intel-graphics-compiler@${FLAVOR} \
		libigdgmm.so:multimedia/gmmlib

FLAVORS=	llvm22

CONFLICTS_INSTALL=	${PORTNAME}-*

USES=		cmake compiler:c++20-lang localbase:ldflags pkgconfig
USE_GITHUB=	yes
USE_LDCONFIG=	yes
GH_ACCOUNT=	intel
CXXFLAGS+=	-fexperimental-library
CMAKE_ON=	NEO_DISABLE_LTO RELEASE_WITH_REGKEYS SKIP_UNIT_TESTS SUPPORT_DG1
CMAKE_OFF=	CCACHE_ALLOWED
CMAKE_ARGS=	-DNEO_OCL_DRIVER_VERSION:STRING="${DISTVERSIONFULL}"
PLIST_FILES=	bin/ocloc \
		bin/ocloc-${DISTVERSION:R:R}.1 \
		etc/OpenCL/vendors/intel.icd \
		include/ocloc_api.h \
		lib/intel-opencl/libigdrcl.so \
		lib/libocloc.so \
		${NULL}

OPTIONS_DEFINE=	L0 VAAPI
OPTIONS_DEFAULT=VAAPI

L0_DESC=		oneAPI Level Zero support
L0_BUILD_DEPENDS=	level-zero>=1.0:devel/level-zero
L0_CMAKE_BOOL=		BUILD_WITH_L0
L0_CMAKE_ON=		-DNEO_VERSION_BUILD:STRING="0"
L0_PLIST_FILES=		lib/libze_intel_gpu.so.1 \
			lib/libze_intel_gpu.so.1.3.0

VAAPI_BUILD_DEPENDS=	${LOCALBASE}/include/va/va.h:multimedia/libva
VAAPI_CMAKE_BOOL_OFF=	DISABLE_LIBVA

post-patch:
	@${REINPLACE_CMD} -e '/-Werror/d' \
		-e '/FORCE_RESPONSE_FILE/d' \
		${WRKSRC}/CMakeLists.txt
	@${REINPLACE_CMD} -e '/OCL_ICD_VENDORDIR/s,/etc,${PREFIX}&,' \
		${WRKSRC}/package.cmake

post-install:
# install/strip has no effect on install(FILES), so strip manually
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/* \
		${STAGEDIR}${PREFIX}/lib/libocloc.so \
		${STAGEDIR}${PREFIX}/lib/intel-opencl/*.so
	${RLN} ${STAGEDIR}${PREFIX}/bin/ocloc-${DISTVERSION:R:R}.1 \
		${STAGEDIR}${PREFIX}/bin/ocloc

.include <bsd.port.mk>
