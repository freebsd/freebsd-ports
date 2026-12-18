PORTNAME=	intel-graphics-compiler
DISTVERSIONPREFIX=	v
DISTVERSION=	2.44.5
CATEGORIES=	devel
PKGNAMESUFFIX=	-${FLAVOR}

MAINTAINER=	ahze@FreeBSD.org
COMMENT=	Intel Graphics Compiler for OpenCL

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	only Intel GPUs on x86 are supported

BUILD_DEPENDS=	vc-intrinsics-${FLAVOR}>=0.27.0:devel/vc-intrinsics@${FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mako>0:textproc/py-mako@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>0:devel/py-pyyaml@${PY_FLAVOR}
LIB_DEPENDS=	libLLVM-${FLAVOR:S/llvm//}.so:devel/${FLAVOR} \
		libopencl-clang.so.${FLAVOR:S/llvm//}.1:devel/opencl-clang@${FLAVOR} \
		libLLVMSPIRVLib.so.${FLAVOR:S/llvm//}.1:devel/spirv-llvm-translator@${FLAVOR} \
		libzstd.so:archivers/zstd

FLAVORS=	llvm22

CONFLICTS_INSTALL=	${PORTNAME}-llvm*

USES=		bison cmake compiler:c++17-lang python:build
USE_GITHUB=	yes
USE_LDCONFIG=	yes
GH_ACCOUNT=	intel
GH_TUPLE=	KhronosGroup:SPIRV-Headers:5c6004e:headers/../SPIRV-Headers \
		KhronosGroup:SPIRV-Tools:ef96ed7:tools/../SPIRV-Tools
CMAKE_ARGS=	-DCMAKE_PREFIX_PATH:PATH="${LOCALBASE}/${FLAVOR}" \
		-DIGC_OPTION__LLVM_PREFERRED_VERSION:STRING="${FLAVOR:S/llvm//}.1.0" \
		-DIGC_OPTION__VC_INTRINSICS_MODE:STRING=Prebuilds
CFLAGS+=	-Wno-macro-redefined # __fastcall
LDFLAGS+=	-Wl,-z,nodelete # prevent dlclose() -> llvm_shutdown() crash
PLIST_SUB=	ARCH_SUFX=${ARCH:S/aarch//:S/amd//:S/i386/32/:S/x86_//}

post-patch:
# lang/python* don't install unsuffixed symlinks
	@${REINPLACE_CMD} -i .python \
		-e '/EXECUTABLE/s/"python"/"${PYTHON_CMD:T}"/' \
		-e '/IGC_PYTHON/s/"python"/"${PYTHON_CMD:T}"/' \
		${WRKSRC}/IGC/CMakeLists.txt \
		${WRKSRC}/IGC/BiFModule/linux/CMakeLists.txt
# Disable debug symbols unless WITH_DEBUG passed via CXXFLAGS and use sh for linker script
	@${REINPLACE_CMD} -e 's/"-g"//' \
		-e 's,bash $${IGC_BUILD__PROJ_SYMBOL_SCRIPT_COPY_PATH},${SH} $${IGC_BUILD__PROJ_SYMBOL_SCRIPT_COPY_PATH},' \
		${WRKSRC}/IGC/CMakeLists.txt
# Search LLVMSPIRVLib.pc where devel/spirv-llvm-translator installs
	@${REINPLACE_CMD} -e '/pkgconfig/s,$${_libdir},&/../libdata,' \
		${WRKSRC}/IGC/cmake/modules/FindSPIRVLLVMTranslator.cmake

.include <bsd.port.mk>
