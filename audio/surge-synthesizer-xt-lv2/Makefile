PORTNAME=	surge-synthesizer-xt
DISTVERSIONPREFIX=	v
DISTVERSION=	1.4.0
CATEGORIES=	audio
PKGNAMESUFFIX=	-lv2

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Surge Synthesizer (XT) LV2 and VST plug-in
WWW=		https://surge-synthesizer.github.io/ \
		https://github.com/surge-synthesizer/surge

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

NOT_FOR_ARCHS=	armv7 i386 powerpc riscv64 # see https://github.com/surge-synthesizer/surge/issues/6363
NOT_FOR_ARCHS_REASON=	32 Bit Builds are only available on Windows; simde doesn't support riscv64

BUILD_DEPENDS=	lv2>0:audio/lv2 \
		gmake>0:devel/gmake \
		${LOCALBASE}/include/simde/simde-common.h:devel/simde \
		${LOCALBASE}/include/nanosvg.h:graphics/nanosvg \
		bash:shells/bash
LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libjack.so:audio/jack \
		libsamplerate.so:audio/libsamplerate \
		libfreetype.so:print/freetype2 \
		libfontconfig.so:x11-fonts/fontconfig \
		libxkbcommon.so:x11/libxkbcommon \
		libxcb-util.so:x11/xcb-util \
		libxcb-cursor.so:x11/xcb-util-cursor \
		libxcb-keysyms.so:x11/xcb-util-keysyms
# alsa-lib is pulled in for JUCE/CMake ALSA detection even though the LV2 plugin
# does not use it directly; see https://github.com/surge-synthesizer/surge/issues/5997

USES=		cmake compiler:c++17-lang gnome localbase:ldflags pkgconfig python:build shebangfix xorg # older llvm compiler fails because of -Werror -Wno-nan-infinity-disabled
USE_GNOME=	cairo
USE_XORG=	x11 xcb xcursor xinerama xrandr

USE_GITHUB=	yes
GH_ACCOUNT=	surge-synthesizer
GH_PROJECT=	surge

DATADIR=	${PREFIX}/share/surge-xt

CMAKE_ON=	SURGE_BUILD_LV2 \
		SURGE_SKIP_VST3
CMAKE_ON+=	SURGE_SKIP_WERROR # fix breakage, see https://github.com/surge-synthesizer/surge/issues/8410
CMAKE_OFF=	JUCE_PLUGINHOST_VST3 JUCE_PLUGINHOST_VST \
		SURGE_BUILD_CLAP \
		SURGE_BUILD_TESTRUNNER \
		ENABLE_LTO

CFLAGS+=	-Wno-nan-infinity-disabled -Wno-unknown-warning-option # workaround for https://github.com/surge-synthesizer/surge/issues/7730
CXXFLAGS+=	-DPLUGIN_API="" -Dstricmp=strcasecmp -Dstrnicmp=strncasecmp -Dstrnicmp16=strncasecmp # for Juce

.if !defined(WITH_DEBUG)
CFLAGS+=	-O3 -ffast-math
CXXFLAGS+=	-O3 -ffast-math
.endif

GH_TUPLE=	surge-synthesizer:eurorack:888298b0e3ec5daabf96c5ab912ffc42825a2b4c:surge_synthesizer_eurorack/libs/eurorack/eurorack \
		fmtlib:fmt:e424e3f2e607da02742f73db84873b8084fc714c:fmtlib_fmt/libs/fmt \
		surge-synthesizer:JUCE:70968302854962bd989aac3fa1765d0b0e88ea1c:surge_synthesizer_JUCE/libs/JUCE \
		LuaJIT:LuaJIT:18b087cd2cd4ddc4a79782bf155383a689d5093d:LuaJIT_LuaJIT/libs/luajitlib/LuaJIT \
		scikit-build:cmake-FindVcvars:b859bf0ffd1ca447b09a6384c99846fcfe3e27b7:scikit_build_cmake_find_vcvars/libs/luajitlib/cmake \
		simd-everywhere:simde:71fd833d9666141edcd1d3c109a80e228303d8d7:simd_everywhere_simde/libs/simde \
		surge-synthesizer:tuning-library:5a18353a0444caa068b648383cae37d156b97e1c:surge_synthesizer_tuning_library/libs/tuning-library \
		ODDSound:MTS-ESP:ec13f5749ea8c4ad45158477ce284082f3ce4e0d:ODDSound_MTS_ESP/libs/oddsound-mts/MTS-ESP \
		taocpp:PEGTL:64af78c6a7959cd5753ad165ec9f65591aa96f2d:taocpp_PEGTL/libs/PEGTL \
		surge-synthesizer:pffft:d027f2a290ca0047d95513c2a20570d13557e381:surge_synthesizer_pffft/libs/pffft \
		pybind:pybind11:7c33cdc2d39c7b99a122579f53bc94c8eb3332ff:pybind_pybind11/libs/pybind11 \
		avaneev:r8brain-free-src:b3f0753d90b3325b8ea8a08fd699e8e6db26e5b5:avaneev_r8brain_free_src/libs/r8brain-free-src \
		facebook:zstd:92505deb29bc17fe014ed918e67f15a84d70b230:facebook_zstd/libs/zstd \
		surge-synthesizer:sst-basic-blocks:3680738364876bf5bbd2bfd70b873562eb660916:surge_synthesizer_sst_basic_blocks/libs/sst/sst-basic-blocks \
		surge-synthesizer:sst-cmake:49008aacfe82507be59b08f25809cc271cdc0bf6:surge_synthesizer_sst_cmake/libs/sst/sst-cmake \
		surge-synthesizer:sst-cpputils:52c4b749c0e155077ee1df79fee5d237bef7a1a8:surge_synthesizer_sst_cpputils/libs/sst/sst-cpputils \
		surge-synthesizer:sst-effects:987b39dcb2e2e61e6225c3bc390fd00da824d226:surge_synthesizer_sst_effects/libs/sst/sst-effects \
		surge-synthesizer:sst-filters:36cd4d23bc6ce5267477f25f6224f10361d7b654:surge_synthesizer_sst_filters/libs/sst/sst-filters \
		surge-synthesizer:sst-plugininfra:76299044b444c414e05c9aeb084d9792813be6dc:surge_synthesizer_sst_plugininfra/libs/sst/sst-plugininfra \
		surge-synthesizer:sst-waveshapers:dd12f31a5a9016c9895e52d1a00eee0e1eebe6ce:surge_synthesizer_sst_waveshapers/libs/sst/sst-waveshapers \
		sudara:melatonin_inspector:9e91e4e3d6cc41688c8d2108ef7ed33c1a90dcc9:sudara_melatonin_inspector/libs/melatonin_inspector \
		free-audio:clap:195b42a004144fab0b3cf95e9c067187d15365b7:free_audio_clap/libs/clap-juce-extensions/clap-libs/clap \
		free-audio:clap-helpers:a380c978f429103e08afc1d17e9efbf3e3c96ee2:free_audio_clap_helpers/libs/clap-juce-extensions/clap-libs/clap-helpers \
		free-audio:clap-juce-extensions:3837f4a6ed2ab0ba46aba69ae5b7041c7c64ce74:free_audio_clap_juce_extensions/libs/clap-juce-extensions \
		gulrak:filesystem:614bbe87b80435d87ab8791564370e0c1d13627d:gulrak_filesystem/libs/sst/sst-plugininfra/libs/filesystem/ghc-filesystem \
		richgel999:miniz:16413c213de38e703d883006193734e8b1178d5d:richgel999_miniz/libs/sst/sst-plugininfra/libs/miniz

BINARY_ALIAS=	make=${LOCALBASE}/bin/gmake python=${PYTHON_CMD}

PORTSCOUT=	ignore:1 # conflicts with old-gen audio/surge-synthesizer-lv2

.include <bsd.port.options.mk>

.if ${ARCH} == armv6 || ${ARCH} == armv7 || ${ARCH} == aarch64
CMAKE_ARGS+=	-DARM_NATIVE=native # based on https://github.com/surge-synthesizer/surge/tree/release/1.9.0#building-for-arm-platforms
.endif

.if ${ARCH:Mpowerpc64*}
CMAKE_ON+=	SURGE_SKIP_LUA # LuaJIT has no ppc64 backend
CFLAGS+=	-Wno-deprecated-altivec-src-compat # simde vector-bool warning is fatal under -Werror
CXXFLAGS+=	-Wno-deprecated-altivec-src-compat
.endif
CMAKE_ARGS+=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility, see https://github.com/surge-synthesizer/surge/issues/8605

.include <bsd.port.pre.mk>

post-patch:
.if ${OPSYS} == FreeBSD
	#@${REINPLACE_CMD} -e 's|move (group)|std::move (group)|g' \
	#	${WRKSRC}/libs/JUCE/modules/juce_audio_processors/utilities/juce_AudioProcessorValueTreeState.cpp
.endif

.include <bsd.port.post.mk>
