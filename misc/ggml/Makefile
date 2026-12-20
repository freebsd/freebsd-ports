PORTNAME=	ggml
DISTVERSIONPREFIX=	v
DISTVERSION=	1.3.0
CATEGORIES=	misc # machine-learning
DIST_SUBDIR=	${PORTNAME}-${DISTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Tensor library for machine learning
WWW=		https://github.com/ggml-org/ggml

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BROKEN_i386=	compilation fails: LLVM ERROR: out of memory

BUILD_DEPENDS=	spirv-headers>0:graphics/spirv-headers

USES=		cmake:testing compiler:c++17-lang llvm:build,min=22 python:run shebangfix
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	ggml-org google:shader KhronosGroup:glslang,spheaders,sptools
GH_PROJECT=	shaderc:shader glslang:glslang SPIRV-Headers:spheaders \
		SPIRV-Tools:sptools
GH_TAGNAME=	${POP_SHADER}:shader ${POP_GLSLANG}:glslang \
		${POP_SPIRV_HEADERS}:spheaders ${POP_SPIRV_TOOLS}:sptools

# Third-party software sources tagged at specific versions.
POP_SHADER=		b64fd42c4a2a9d501c47aca5d3571f7673a5e9cc
POP_GLSLANG=		e1b562a8bed273a02f30b59b66a5d499793cede5
POP_SPIRV_HEADERS=	04fd3caa1e8267e4d95c806cad901181728e1006
POP_SPIRV_TOOLS=	ef96ed763b43b59b33b31b362f09a02b729fa1c9

CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	GGML_NATIVE \
		GGML_BUILD_TESTS \
		GGML_BUILD_EXAMPLES \
		GGML_SSE42 \
		GGML_AVX \
		GGML_AVX2 \
		GGML_BMI2 \
		GGML_FMA \
		GGML_F16C
CMAKE_TESTING_ON=	GGML_BUILD_TESTS

SO_SUFFIX=	${PORTVERSION}

BINARY_ALIAS=	git=false

PLIST_SUB+=	SO_SUFFIX=${SO_SUFFIX}

OPTIONS_DEFINE=		VULKAN
OPTIONS_DEFAULT=	VULKAN
OPTIONS_SUB=		yes

VULKAN_CMAKE_BOOL=	GGML_VULKAN
VULKAN_BUILD_DEPENDS=	vulkan-headers>0:graphics/vulkan-headers
VULKAN_LIB_DEPENDS=	libvulkan.so:graphics/vulkan-loader

# tests as of 0.29.0: 95% tests passed, 1 tests failed out of 21 # 1 test (test-backend-ops) failed due to OOM in a Vulkan device

# Base directory of where the third-party source tarballs are expected by the
# build.
build_dir=	${BUILD_WRKSRC}/vk-shaderc/_deps

post-extract:
	# Place sources where the build expects them to avoid fetching over the
	# network during the build.
.for s d in google-shaderc-${POP_SHADER} shaderc \
	KhronosGroup-glslang-${POP_GLSLANG} glslang \
	KhronosGroup-SPIRV-Headers-${POP_SPIRV_HEADERS} spirv-headers \
	KhronosGroup-SPIRV-Tools-${POP_SPIRV_TOOLS} spirv-tools

	@${MKDIR} ${build_dir}/${d}-subbuild/${d}-populate-prefix/src
	@${CP} ${_DISTDIR}/${s}_GH0.tar.gz \
		${build_dir}/${d}-subbuild/${d}-populate-prefix/src/archive.tar
.endfor

.include <bsd.port.mk>
