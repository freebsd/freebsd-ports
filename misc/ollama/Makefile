PORTNAME=	ollama
DISTVERSIONPREFIX=	v
DISTVERSION=	0.40.25
CATEGORIES=	misc # machine-learning

## Q: Why does misc/ollama use the fork yurivict/ollama ?
## A: Because Ollama's upstream refused to accept FreeBSD patches because Ollama doesn't have CI for FreeBSD and they believe that such patches would
##    be deteriorating if not tested all the time.
##    They refused to accept patches in their Discord channel.
##    It is possible to patch exising Go sources using patches under files/ but not when whole Go modules with their own dependencies are added.
##    Such dependenies would not be fetched from GoLang servers because they look only at the original ollama/ollama repo content.
##    This makes it necessary to have a fork.

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Run text/image LLMs and programming APIs locally and in the cloud
WWW=		https://ollama.com \
		https://github.com/ollama/ollama

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=		amd64
ONLY_FOR_ARCHS_REASON=	heavily relies on SIMD, no HW to test on arm and other architectures, also errors out: Unsupported ARM target OS: FreeBSD # patches are welcome

BROKEN_i386=	fails to compile: x/mlxrunner/mlx/memory.go:40:11: 1 << (4 * 10) (untyped int constant 1099511627776) overflows int

BUILD_DEPENDS=	bash:shells/bash \
		${LOCALBASE}/include/miniaudio/miniaudio.h:audio/miniaudio \
		${LOCALBASE}/include/nlohmann/json_fwd.hpp:devel/nlohmann-json \
		${LOCALBASE}/include/stb/stb_image.h:devel/stb \
		patchelf:sysutils/patchelf

USES=		cmake:indirect cpe go:modules localbase python:build pkgconfig
USE_RC_SUBR=	ollama

USE_GITHUB=	nodefault
GH_TUPLE=	mlc-ai:xgrammar:v0.2.7:xgrammar/xgrammar

GO_MODULE=	github.com/yurivict/${PORTNAME} # fork with FreeBSD patches
GO_TARGET=	.
GO_ENV+=	CGO_CXXFLAGS="${CXXFLAGS}"

LLAMA_CPP_VERSION=	b13494 # from the LLAMA_CPP_VERSION file in the llama.cpp repo
LLAMA_CPP_UI_VERSION=	b11738
LLAMA_CPP_SO_VERSION=	1.2.0
GGML_SO_VERSION=	1.3.0
MLX_CORE_VERSION=	0.31.2
MLX_C_VERSION=		fba4470b89073180056c9ea46c443051375f7399
JSON_VERSION=		3.11.3

DISTFILES+=	${LLAMA_CPP_VERSION}.tar.gz:llamasrc \
		llama-${LLAMA_CPP_UI_VERSION}-ui.tar.gz:llamasrc
MASTER_SITES+=	https://github.com/ggml-org/llama.cpp/archive/refs/tags/:llamasrc \
		https://github.com/ggml-org/llama.cpp/releases/download/${LLAMA_CPP_UI_VERSION}/:llamasrc

PLIST_FILES=	bin/${PORTNAME} \
		bin/ollama-limit-gpu-layers

OPTIONS_GROUP=		BACKENDS
OPTIONS_GROUP_BACKENDS=	CPU VULKAN MLX
OPTIONS_DEFAULT=	CPU VULKAN MLX

CPU_DESC=		Build CPU backend shared libraries for various SIMD instruction sets
CPU_PLIST_FILES=	lib/ollama/llama-server \
			lib/ollama/llama-quantize \
			lib/ollama/libggml-base.so \
			lib/ollama/libggml-base.so.${GGML_SO_VERSION:R:R} \
			lib/ollama/libggml-base.so.${GGML_SO_VERSION} \
			lib/ollama/libggml.so \
			lib/ollama/libggml.so.${GGML_SO_VERSION:R:R} \
			lib/ollama/libggml.so.${GGML_SO_VERSION} \
			lib/ollama/libllama-common.so \
			lib/ollama/libllama-common.so.${LLAMA_CPP_SO_VERSION:R:R} \
			lib/ollama/libllama-common.so.${LLAMA_CPP_SO_VERSION} \
			lib/ollama/libllama-quantize-impl.so \
			lib/ollama/libllama-server-impl.so \
			lib/ollama/libllama.so \
			lib/ollama/libllama.so.${LLAMA_CPP_SO_VERSION:R:R} \
			lib/ollama/libllama.so.${LLAMA_CPP_SO_VERSION} \
			lib/ollama/libmtmd.so \
			lib/ollama/libmtmd.so.${LLAMA_CPP_SO_VERSION:R:R} \
			lib/ollama/libmtmd.so.${LLAMA_CPP_SO_VERSION}

VULKAN_DESC=		Build Vulkan GPU backend shared library
VULKAN_BUILD_DEPENDS=	${LOCALBASE}/include/vulkan/vulkan.h:graphics/vulkan-headers
#VULKAN_BUILD_DEPENDS+=	glslc:graphics/shaderc # bundled as per sources.json
#VULKAN_BUILD_DEPENDS+=	${LOCALBASE}/share/cmake/SPIRV-Headers/SPIRV-HeadersConfig.cmake:graphics/spirv-headers # bundled as per sources.json
VULKAN_LIB_DEPENDS=	libvulkan.so:graphics/vulkan-loader
VULKAN_PLIST_FILES=	lib/ollama/vulkan/libggml-vulkan.so

MLX_DESC=		Build MLX backend for image generation (CPU)
MLX_BUILD_DEPENDS=	${LOCALBASE}/lib/cmake/fmt/fmt-config.cmake:devel/libfmt
MLX_LIB_DEPENDS=	libopenblas.so:math/openblas
MLX_PLIST_FILES=	lib/ollama/libmlx.so \
			lib/ollama/libmlxc.so

_CMAKE_FLAGS=	-DCMAKE_BUILD_TYPE=Release \
		-DGGML_BACKEND_DL=ON \
		-DGGML_BACKEND_DIR=${PREFIX}/lib/ollama \
		-DFETCHCONTENT_FULLY_DISCONNECTED=ON \
		-DFETCHCONTENT_SOURCE_DIR_LLAMA_CPP=${WRKDIR}/llama.cpp-${LLAMA_CPP_VERSION} \
		-DOLLAMA_LLAMA_CPP_SKIP_COMPAT_PATCH=ON \
		-DLLAMA_BUILD_NUMBER=${LLAMA_CPP_VERSION:S/b//}

.include <bsd.port.options.mk>

.if ${ARCH} == "amd64" || ${ARCH} == "i386"
CPU_PLIST_FILES+=	lib/ollama/libggml-cpu-alderlake.so \
			lib/ollama/libggml-cpu-cannonlake.so \
			lib/ollama/libggml-cpu-cascadelake.so \
			lib/ollama/libggml-cpu-cooperlake.so \
			lib/ollama/libggml-cpu-haswell.so \
			lib/ollama/libggml-cpu-icelake.so \
			lib/ollama/libggml-cpu-ivybridge.so \
			lib/ollama/libggml-cpu-piledriver.so \
			lib/ollama/libggml-cpu-sandybridge.so \
			lib/ollama/libggml-cpu-sapphirerapids.so \
			lib/ollama/libggml-cpu-skylakex.so \
			lib/ollama/libggml-cpu-sse42.so \
			lib/ollama/libggml-cpu-x64.so \
			lib/ollama/libggml-cpu-zen4.so
.endif

.if ${PORT_OPTIONS:MVULKAN}
_CMAKE_FLAGS+=	-DOLLAMA_LLAMA_BACKENDS=vulkan
.endif

.if ${PORT_OPTIONS:MMLX}
GO_BUILDFLAGS+=	-tags mlx
DISTFILES+=	v${MLX_CORE_VERSION}.tar.gz:mlxsrc \
		${MLX_C_VERSION}.tar.gz:mlxcsrc \
		json.tar.xz:jsonsrc
MASTER_SITES+=	https://github.com/ml-explore/mlx/archive/refs/tags/:mlxsrc \
		https://github.com/ml-explore/mlx-c/archive/:mlxcsrc \
		https://github.com/nlohmann/json/releases/download/v${JSON_VERSION}/:jsonsrc
.endif

post-extract:
	# Copy pre-built UI assets into llama.cpp source tree so the build
	# can embed them without running npm or downloading from Hugging Face.
	@${MKDIR} ${WRKDIR}/llama.cpp-${LLAMA_CPP_VERSION}/tools/ui/dist && \
		${CP} -r ${WRKDIR}/llama-${LLAMA_CPP_UI_VERSION}/* \
		${WRKDIR}/llama.cpp-${LLAMA_CPP_VERSION}/tools/ui/dist/

post-patch:
	# Apply llama.cpp laguna model patch (adds llama_model_laguna class)
	#@${PATCH} -d ${WRKDIR}/llama.cpp-${LLAMA_CPP_VERSION} -p1 \
	#	< ${WRKSRC}/llama/compat/models/003-llama-cpp-laguna.patch
	# Apply Ollama llama.cpp compat hooks patch (vision model support)
	@${PATCH} -d ${WRKDIR}/llama.cpp-${LLAMA_CPP_VERSION} -p1 \
		< ${WRKSRC}/llama/compat/001-llama-cpp-hooks.patch
	# FreeBSD: copy llm/llm_freebsd.go for LlamaServerSysProcAttr
	@${CP} ${FILESDIR}/llm_freebsd.go ${WRKSRC}/llm/
	# update version in version.go
	@${REINPLACE_CMD} -e 's|var Version string = "0.0.0"|var Version string = "${PORTVERSION}"|g' \
		${WRKSRC}/version/version.go
	# expand WRKSRC in cmake/mlx/CMakeLists.txt
	@${REINPLACE_CMD} -e 's|%%WRKSRC%%|${WRKSRC}|g' \
		${WRKSRC}/cmake/mlx/CMakeLists.txt
	# patch llama.cpp for F_DUPFD_CLOEXEC, see https://github.com/ggml-org/ggml/issues/1683
	@${REINPLACE_CMD} -e 's/CMAKE_SYSTEM_NAME MATCHES "OpenBSD"/CMAKE_SYSTEM_NAME MATCHES "OpenBSD|FreeBSD"/' \
		${WRKDIR}/llama.cpp-${LLAMA_CPP_VERSION}/ggml/src/CMakeLists.txt

pre-build-CPU-on:
	@${MKDIR} ${WRKSRC}/build && \
		cd ${WRKSRC}/build && \
		${CMAKE_BIN} ${_CMAKE_FLAGS} .. && \
		${MAKE_CMD} ollama-llama-server-local

pre-build-VULKAN-on:
.if !${PORT_OPTIONS:MCPU} && !${PORT_OPTIONS:MMLX}
	@${MKDIR} ${WRKSRC}/build && \
		cd ${WRKSRC}/build && \
		${CMAKE_BIN} ${_CMAKE_FLAGS} ..
.endif
	@cd ${WRKSRC}/build && \
		${MAKE_CMD} ollama-llama-server-vulkan

post-patch-VULKAN-on:
	@${REINPLACE_CMD} -E \
		'/"[^"]+"[[:space:]]*:[[:space:]]*\{/ { \
			h; \
			s/.*"([^"]+)"[[:space:]]*:.*/\1/; \
			x; \
		}; \
		/"url"[[:space:]]*:/ { \
			G; \
			s|"https://codeload\.github\.com/[^"]+/([^"/]+)"(.*)\n(.*)|"file://${DISTDIR}${DIST_SUBDIR:D/${DIST_SUBDIR}}/\3-\1.tar.gz"\2|; \
		}' \
		${WRKDIR}/llama.cpp-*/ggml/src/ggml-vulkan/cmake/shaderc/sources.json

post-patch-MLX-on:
	# FreeBSD compatibility fix: netinet/in.h (defines IPPROTO_TCP) is not
	# pulled in transitively by netinet/tcp.h on FreeBSD as it is on Linux.
	@${AWK} '/^#include <netinet\/tcp.h>/{print "#include <netinet/in.h>";print;next}1' \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/distributed/ring/ring.cpp > \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/distributed/ring/ring.cpp.new && \
		${MV} ${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/distributed/ring/ring.cpp.new \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/distributed/ring/ring.cpp
	# FreeBSD memory size fix: add hw.physmem sysctl query so MLX sets its
	# memory_limit from actual RAM instead of using the 8 GB hardcoded fallback.
	${INSTALL_DATA} ${FILESDIR}/freebsd_memory.h \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/backend/no_gpu/freebsd_memory.h
	@${AWK} '/^#elif defined\(__linux__\)/{print "#elif defined(__FreeBSD__)";print "#include \"mlx/backend/no_gpu/freebsd_memory.h\"";print;next}1' \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/backend/no_gpu/allocator.cpp > \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/backend/no_gpu/allocator.cpp.new && \
		${MV} ${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/backend/no_gpu/allocator.cpp.new \
		${WRKDIR}/mlx-${MLX_CORE_VERSION}/mlx/backend/no_gpu/allocator.cpp
	# FreeBSD fix for mlx-c: Use pre-downloaded mlx source via environment variable
	@${AWK} '/if\(MLX_C_USE_SYSTEM_MLX\)/{print "# FreeBSD: Use pre-downloaded mlx source if OLLAMA_MLX_SOURCE is set";print "if(DEFINED ENV{OLLAMA_MLX_SOURCE})";print "  FetchContent_Declare(";print "    mlx";print "    SOURCE_DIR \"$$ENV{OLLAMA_MLX_SOURCE}\"";print "  )";print "  FetchContent_MakeAvailable(mlx)";print "elseif(MLX_C_USE_SYSTEM_MLX)";next}1' \
		${WRKDIR}/mlx-c-${MLX_C_VERSION}/CMakeLists.txt > \
		${WRKDIR}/mlx-c-${MLX_C_VERSION}/CMakeLists.txt.new && \
		${MV} ${WRKDIR}/mlx-c-${MLX_C_VERSION}/CMakeLists.txt.new \
		${WRKDIR}/mlx-c-${MLX_C_VERSION}/CMakeLists.txt

pre-build-MLX-on:
	@${MKDIR} ${WRKSRC}/build-mlx && \
		cd ${WRKSRC}/build-mlx && \
		OLLAMA_MLX_SOURCE=${WRKDIR}/mlx-${MLX_CORE_VERSION} \
		OLLAMA_MLX_C_SOURCE=${WRKDIR}/mlx-c-${MLX_C_VERSION} \
		${CMAKE_BIN} ${_CMAKE_FLAGS} \
		-DFETCHCONTENT_FULLY_DISCONNECTED:BOOL=ON \
		-DUSE_SYSTEM_FMT:BOOL=ON \
		-DFETCHCONTENT_SOURCE_DIR_JSON:PATH=${WRKDIR}/json \
		-DOLLAMA_SOURCE_DIR:PATH=${WRKSRC} \
		-S ${WRKSRC}/cmake/mlx \
		-B ${WRKSRC}/build-mlx
	@cd ${WRKSRC}/build-mlx && \
		${MAKE_CMD} mlx mlxc

post-install: # pending https://github.com/ollama/ollama/issues/6407
	${INSTALL_SCRIPT} ${FILESDIR}/ollama-limit-gpu-layers ${STAGEDIR}${PREFIX}/bin

post-install-CPU-on:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/ollama
	# versioned libggml-base
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libggml-base.so.${GGML_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${LN} -sf libggml-base.so.${GGML_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/libggml-base.so.${GGML_SO_VERSION:R:R}
	${LN} -sf libggml-base.so.${GGML_SO_VERSION:R:R} \
		${STAGEDIR}${PREFIX}/lib/ollama/libggml-base.so
	# versioned libggml (XXX why is this needed to be done manually?)
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libggml.so.${GGML_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${LN} -sf libggml.so.${GGML_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/libggml.so.${GGML_SO_VERSION:R:R}
	${LN} -sf libggml.so.${GGML_SO_VERSION:R:R} \
		${STAGEDIR}${PREFIX}/lib/ollama/libggml.so
	# versioned libllama-common
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libllama-common.so.${LLAMA_CPP_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${LN} -sf libllama-common.so.${LLAMA_CPP_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/libllama-common.so.${LLAMA_CPP_SO_VERSION:R:R}
	${LN} -sf libllama-common.so.${LLAMA_CPP_SO_VERSION:R:R} \
		${STAGEDIR}${PREFIX}/lib/ollama/libllama-common.so
	# versioned libllama
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libllama.so.${LLAMA_CPP_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${LN} -sf libllama.so.${LLAMA_CPP_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/libllama.so.${LLAMA_CPP_SO_VERSION:R:R}
	${LN} -sf libllama.so.${LLAMA_CPP_SO_VERSION:R:R} \
		${STAGEDIR}${PREFIX}/lib/ollama/libllama.so
	# versioned libmtmd (XXX why is this needed to be done manually?))
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libmtmd.so.${LLAMA_CPP_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${LN} -sf libmtmd.so.${LLAMA_CPP_SO_VERSION} \
		${STAGEDIR}${PREFIX}/lib/ollama/libmtmd.so.${LLAMA_CPP_SO_VERSION:R:R}
	${LN} -sf libmtmd.so.${LLAMA_CPP_SO_VERSION:R:R} \
		${STAGEDIR}${PREFIX}/lib/ollama/libmtmd.so
	# unversioned impl libs needed at runtime by llama-server and llama-quantize
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libllama-server-impl.so \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/libllama-quantize-impl.so \
		${STAGEDIR}${PREFIX}/lib/ollama/
	# binaries
	${INSTALL_PROGRAM} ${WRKSRC}/build/lib/ollama/llama-server \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${INSTALL_PROGRAM} ${WRKSRC}/build/lib/ollama/llama-quantize \
		${STAGEDIR}${PREFIX}/lib/ollama/
	# cpu-variant SIMD backend DSOs
	@for f in ${WRKSRC}/build/lib/ollama/libggml-cpu*.so; do \
		${INSTALL_LIB} $$f ${STAGEDIR}${PREFIX}/lib/ollama/; \
	done

post-install-VULKAN-on: # adjust URLs in ggml/src/ggml-vulkan/cmake/shaderc/sources.json to point to ${DISTFILES} folder
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/ollama/vulkan
	${INSTALL_LIB} ${WRKSRC}/build/lib/ollama/vulkan/libggml-vulkan.so \
		${STAGEDIR}${PREFIX}/lib/ollama/vulkan/
	# Fix RPATH: libggml-base.so.0 lives in the parent directory
	patchelf --set-rpath '$$ORIGIN:$$ORIGIN/..' \
		${STAGEDIR}${PREFIX}/lib/ollama/vulkan/libggml-vulkan.so

post-install-MLX-on:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/ollama
	${INSTALL_LIB} ${WRKSRC}/build-mlx/lib/ollama/libmlx.so \
		${STAGEDIR}${PREFIX}/lib/ollama/
	${INSTALL_LIB} ${WRKSRC}/build-mlx/lib/ollama/libmlxc.so \
		${STAGEDIR}${PREFIX}/lib/ollama/
	patchelf --set-rpath '$$ORIGIN' ${STAGEDIR}${PREFIX}/lib/ollama/libmlx.so
	patchelf --set-rpath '$$ORIGIN' ${STAGEDIR}${PREFIX}/lib/ollama/libmlxc.so

do-test:
	@cd ${WRKSRC} && \
		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${GO_ENV} ${GO_CMD} test ./...

Makefile.bundled: extract # convert ggml/src/ggml-vulkan/cmake/shaderc/sources.json into MASTER_SITES/DISTFILES
	@jq -r ' \
		to_entries | \
		map( \
			.key as $$k | \
			(.key | gsub("-"; "_")) as $$g | \
			(.value.url | split("/") | last) as $$rev | \
			"MASTER_SITES+=\t" + .value.url + "?dummy=/:" + $$g + "\n" + \
			"DISTFILES+=\t" + $$k + "-" + $$rev + ".tar.gz:" + $$g \
		) | join("\n") \
	' ${WRKDIR}/llama.cpp-*/ggml/src/ggml-vulkan/cmake/shaderc/sources.json > ${.TARGET}

.include <Makefile.bundled>
.include <bsd.port.mk>
