PORTNAME=	electron
DISTVERSIONPREFIX=	v
DISTVERSION=	${ELECTRON_VER}
PORTREVISION=	1
PULSEMV=	16
PULSEV=		${PULSEMV}.1
CATEGORIES=	devel
MASTER_SITES=	https://github.com/tagattie/FreeBSD-Electron/releases/download/v45.6.1/:chromium \
		https://freedesktop.org/software/pulseaudio/releases/:pulseaudio
PKGNAMESUFFIX=	${ELECTRON_VER_MAJOR}
DISTFILES=	chromium-${CHROMIUM_VER}${EXTRACT_SUFX}.0:chromium \
		chromium-${CHROMIUM_VER}${EXTRACT_SUFX}.1:chromium \
		pulseaudio-${PULSEV}.tar.gz:pulseaudio
DIST_SUBDIR=	${PORTNAME}
EXTRACT_ONLY=	${DISTFILES:C/:[^:]+$//:C/chromium-${CHROMIUM_VER}${EXTRACT_SUFX}\.[0-9]//}

.if make(makesum)
MASTER_SITES+=	https://registry.npmjs.org/@esbuild/freebsd-arm64/-/freebsd-arm64-${ESBUILD_VER}.tgz?dummy=/:esbuild_arm64 \
		https://registry.npmjs.org/@esbuild/freebsd-x64/-/freebsd-x64-${ESBUILD_VER}.tgz?dummy=/:esbuild_x64 \
		https://registry.npmjs.org/@typescript/typescript-freebsd-arm64/-/typescript-freebsd-arm64-${TYPESCRIPT_VER}.tgz?dummy=/:typescript_arm64 \
		https://registry.npmjs.org/@typescript/typescript-freebsd-x64/-/typescript-freebsd-x64-${TYPESCRIPT_VER}.tgz?dummy=/:typescript_x64
DISTFILES+=	esbuild-freebsd-arm64-${ESBUILD_VER}.tgz:esbuild_arm64 \
		esbuild-freebsd-x64-${ESBUILD_VER}.tgz:esbuild_x64 \
		typescript-freebsd-arm64-${TYPESCRIPT_VER}.tgz:typescript_arm64 \
		typescript-freebsd-x64-${TYPESCRIPT_VER}.tgz:typescript_x64
.else
MASTER_SITES+=	https://registry.npmjs.org/@esbuild/freebsd-${GO_ARCH}/-/freebsd-${GO_ARCH}-${ESBUILD_VER}.tgz?dummy=/:esbuild_${GO_ARCH} \
		https://registry.npmjs.org/@typescript/typescript-freebsd-${GO_ARCH}/-/typescript-freebsd-${GO_ARCH}-${TYPESCRIPT_VER}.tgz?dummy=/:typescript_${GO_ARCH}
DISTFILES+=	esbuild-freebsd-${GO_ARCH}-${ESBUILD_VER}.tgz:esbuild_${GO_ARCH} \
		typescript-freebsd-${GO_ARCH}-${TYPESCRIPT_VER}.tgz:typescript_${GO_ARCH}
.endif

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Build cross-platform desktop apps with JavaScript, HTML, and CSS
WWW=		https://electronjs.org/

LICENSE=	BSD3CLAUSE LGPL21 MPL11 MIT
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/electron/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64

FETCH_DEPENDS=	git:devel/git \
		npm${NODEJS_SUFFIX}>0:www/npm${NODEJS_SUFFIX}
PATCH_DEPENDS=	git:devel/git \
		jq:textproc/jq
BUILD_DEPENDS=	gperf:devel/gperf \
		bindgen:devel/rust-bindgen-cli \
		yasm:devel/yasm \
		${LOCALBASE}/libdata/pkgconfig/dri.pc:graphics/mesa-libs \
		vulkan-headers>0:graphics/vulkan-headers \
		${LOCALBASE}/include/linux/videodev2.h:multimedia/v4l_compat \
		node${NODEJS_VERSION}>0:www/node${NODEJS_VERSION} \
		npm${NODEJS_SUFFIX}>0:www/npm${NODEJS_SUFFIX}
LIB_DEPENDS=	libatk-bridge-2.0.so:accessibility/at-spi2-core \
		libatspi.so:accessibility/at-spi2-core \
		libFLAC.so:audio/flac \
		libopus.so:audio/opus \
		libdbus-1.so:devel/dbus \
		libepoll-shim.so:devel/libepoll-shim \
		libevent.so:devel/libevent \
		libffi.so:devel/libffi \
		libnotify.so:devel/libnotify \
		libpci.so:devel/libpci \
		libnspr4.so:devel/nspr \
		libre2.so:devel/re2 \
		libdrm.so:graphics/libdrm \
		libpng.so:graphics/png \
		libwayland-client.so:graphics/wayland \
		libwebp.so:graphics/webp \
		libdav1d.so:multimedia/dav1d \
		libva.so:multimedia/libva \
		libopenh264.so:multimedia/openh264 \
		libfreetype.so:print/freetype2 \
		libharfbuzz.so:print/harfbuzz \
		libsecret-1.so:security/libsecret \
		libnss3.so:security/nss \
		libexpat.so:textproc/expat2 \
		libxkbcommon.so:x11/libxkbcommon \
		libxshmfence.so:x11/libxshmfence \
		libfontconfig.so:x11-fonts/fontconfig
RUN_DEPENDS=	xdg-open:devel/xdg-utils
TEST_DEPENDS=	git:devel/git \
		${PYTHON_PKGNAMEPREFIX}python-dbusmock>0:devel/py-python-dbusmock@${PY_FLAVOR} \
		sentry-cli:devel/sentry-cli

USES=		bison cargo compiler:c++17-lang cpe display:test gettext-tools \
		gl gmake gnome go:no_targets iconv:wchar_t inotify jpeg \
		localbase:ldflags ninja nodejs:24,build npm:yarn4 pkgconfig \
		python:build,test qt:6 shebangfix tar:xz xorg

CPE_VENDOR=	electronjs
USE_GITHUB=	nodefault
GH_TUPLE=	electron:electron:${DISTVERSIONFULL}:electron \
		nodejs:node:v${NODE_VER}:node \
		nodejs:nan:${NAN_VER}:nan \
		Squirrel:Squirrel.Mac:${SQUIRREL_MAC_VER}:squirrel_mac \
		ReactiveCocoa:ReactiveObjC:${REACTIVEOBJC_VER}:reactiveobjc \
		Mantle:Mantle:${MANTLE_VER}:mantle \
		sparkle-project:Sparkle:${SPARKLE_VER}:sparkle
USE_GL=		gbm gl glesv2
USE_GNOME=	atk cairo gdkpixbuf gtk30 libxml2 libxslt pango
USE_XORG=	x11 xcb xcomposite xcursor xdamage xext xfixes xi xrandr \
		xrender xscrnsaver xtst
USE_QT=		base:build
NPM_PREFETCH_ARCHS=	${ONLY_FOR_ARCHS}
NPM_EXTRACT_WRKSRC=	${WRKDIR}/${PORTNAME}-${ELECTRON_VER}

SHEBANG_FILES=	chrome/tools/build/linux/chrome-wrapper buildtools/linux64/clang-format

CARGO_BUILD=		no
CARGO_CONFIGURE=	no
CARGO_INSTALL=		no
CARGO_TEST=		no

MAKE_ARGS=	-C out/${BUILDTYPE}
ALL_TARGET=	electron electron:node_headers
POST_BUILD_TARGETS=	licenses version
POST_BUILD_DIST_TARGETS=electron_dist_zip electron_chromedriver_zip \
			electron_mksnapshot_zip

LDFLAGS+=	${INOTIFY_LIB}

DATADIR=	${PREFIX}/share/${PORTNAME}${PKGNAMESUFFIX}
BINARY_ALIAS=	python3=${WRKDIR}/python3-S
BUNDLE_LIBS=	yes
TARGET_ORDER_OVERRIDE=	750:cargo-extract

WRKSRC=		${WRKDIR}/src

GN_ARGS+=	clang_use_chrome_plugins=false \
		enable_backup_ref_ptr_support=false \
		enable_hangout_services_extension=true \
		enable_remoting=false \
		enable_resource_allowlist_generation=false \
		fatal_linker_warnings=false \
		icu_use_data_file=false \
		is_clang=true \
		moc_qt6_path="${QT_TOOLDIR}/moc" \
		optimize_webui=true \
		toolkit_views=true \
		treat_warnings_as_errors=false \
		use_allocator_shim=false \
		use_aura=true \
		use_custom_libcxx=true \
		use_custom_libunwind=true \
		use_lld=true \
		use_partition_alloc=true \
		use_partition_alloc_as_malloc=false \
		use_qt5=false \
		use_qt6=true \
		use_sysroot=false \
		use_system_freetype=false \
		use_system_harfbuzz=true \
		use_system_libffi=true \
		use_system_libjpeg=true \
		use_udev=false \
		v8_metagen_libclang_so="${LOCALBASE}/llvm${LLVM_DEFAULT}/lib/libclang.so" \
		v8_metagen_libclang_bindings_dir="${LOCALBASE}/llvm${LLVM_DEFAULT}/lib/python${PYTHON_VER}/site-packages" \
		chrome_pgo_phase=0 \
		extra_cflags="${CFLAGS} -I${LOCALBASE}/include/libepoll-shim ${PINCLUDES}" \
		extra_cxxflags="${CXXFLAGS} -I${LOCALBASE}/include/libepoll-shim ${PINCLUDES}" \
		extra_ldflags="${LDFLAGS}" \
		ffmpeg_branding="${FFMPEG_BRAND}" \
		override_electron_version="${ELECTRON_VER}" \
		v8_builtins_profiling_log_file=""

# TODO: investigate building with these options:
# use_system_minigbm
GN_BOOTSTRAP_FLAGS=	--no-clean --no-rebuild --skip-generate-buildfiles

PLIST_SUB=	ELECTRON_VER=${ELECTRON_VER} \
		ELECTRON_VER_MAJOR=${ELECTRON_VER_MAJOR} \
		ELECTRON_ARCH=${ELECTRON_ARCH}

OPTIONS_DEFINE=		AVX512 CODECS CUPS DEBUG DIST DRIVER KERBEROS LTO PIPEWIRE
OPTIONS_DEFAULT=	AVX512 CODECS CUPS DRIVER KERBEROS PIPEWIRE ALSA PULSEAUDIO SNDIO
OPTIONS_EXCLUDE_aarch64=LTO
OPTIONS_GROUP=		AUDIO
OPTIONS_GROUP_AUDIO=	ALSA PULSEAUDIO SNDIO
OPTIONS_RADIO=		KERBEROS
OPTIONS_RADIO_KERBEROS=	HEIMDAL HEIMDAL_BASE MIT
OPTIONS_SUB=		yes
AVX512_DESC=		Enable AVX512 instructions
CODECS_DESC=		Compile and enable patented codecs like H.264
DIST_DESC=		Build distribution zip files
DRIVER_DESC=		Install chromedriver
HEIMDAL_BASE_DESC=	Heimdal Kerberos (base)
HEIMDAL_DESC=		Heimdal Kerberos (security/heimdal)
MIT_DESC=		MIT Kerberos (security/krb5)
PIPEWIRE_DESC=		Screen capture via PipeWire

ALSA_LIB_DEPENDS=	libasound.so:audio/alsa-lib
ALSA_RUN_DEPENDS=	${LOCALBASE}/lib/alsa-lib/libasound_module_pcm_oss.so:audio/alsa-plugins \
			alsa-lib>=1.1.1_1:audio/alsa-lib
ALSA_VARS=		GN_ARGS+=use_alsa=true
ALSA_VARS_OFF=		GN_ARGS+=use_alsa=false
AVX512_VARS=		GN_ARGS+=allow_avx512=true
AVX512_VARS_OFF=	GN_ARGS+=allow_avx512=false
CODECS_VARS=		GN_ARGS+=proprietary_codecs=true \
			FFMPEG_BRAND="Chrome"
CODECS_VARS_OFF=	GN_ARGS+=proprietary_codecs=false \
			FFMPEG_BRAND="Chromium"
CUPS_LIB_DEPENDS=	libcups.so:print/cups
CUPS_VARS=		GN_ARGS+=use_cups=true
CUPS_VARS_OFF=		GN_ARGS+=use_cups=false
DEBUG_MAKE_ENV=		ELECTRON_OUT_DIR=Debug
DEBUG_MAKE_ENV_OFF=	ELECTRON_OUT_DIR=Release
DEBUG_VARS=		BUILDTYPE=Debug \
			GN_FILE=testing.gn \
			GN_ARGS+=is_debug=true \
			GN_ARGS+=is_component_build=false \
			GN_ARGS+=symbol_level=1 \
			GN_BOOTSTRAP_FLAGS+=--debug \
			WANTSPACE="21 GB"
DEBUG_VARS_OFF=		BUILDTYPE=Release \
			GN_FILE=release.gn \
			GN_ARGS+=blink_symbol_level=0 \
			GN_ARGS+=is_debug=false \
			GN_ARGS+=is_official_build=true \
			GN_ARGS+=symbol_level=0 \
			WANTSPACE="14 GB"
DIST_IMPLIES=		DRIVER
DRIVER_MAKE_ARGS=	chromedriver
HEIMDAL_USES=		gssapi:heimdal
HEIMDAL_BASE_USES=	gssapi:base
KERBEROS_VARS=		GN_ARGS+=use_kerberos=true
KERBEROS_VARS_OFF=	GN_ARGS+=use_kerberos=false
LTO_VARS=		GN_ARGS+=use_thin_lto=true \
			GN_ARGS+=thin_lto_enable_optimizations=true \
			WANTSPACE="14 GB"
LTO_VARS_OFF=		GN_ARGS+=use_thin_lto=false
MIT_USES=		gssapi:mit
PIPEWIRE_LIB_DEPENDS=	libpipewire-0.3.so:multimedia/pipewire
PIPEWIRE_VARS=		GN_ARGS+=rtc_use_pipewire=true \
			GN_ARGS+=rtc_link_pipewire=true
PIPEWIRE_VARS_OFF=	GN_ARGS+=rtc_use_pipewire=false \
			GN_ARGS+=rtc_link_pipewire=false
PULSEAUDIO_VARS=	GN_ARGS+=use_pulseaudio=true \
			PINCLUDES="-I${WRKDIR}/pulseaudio-${PULSEV}/src -DPA_MAJOR=${PULSEMV}"
PULSEAUDIO_VARS_OFF=	GN_ARGS+=use_pulseaudio=false
SNDIO_LIB_DEPENDS=	libsndio.so:audio/sndio
SNDIO_VARS=		GN_ARGS+=use_sndio=true
SNDIO_VARS_OFF=		GN_ARGS+=use_sndio=false

# See ${WRKSRC}/electron/DEPS for CHROMIUM_VER
CHROMIUM_VER=			156.0.8078.129
# See ${WRKSRC}/electron/DEPS for NODE_VER
NODE_VER=			24.23.0
# See ${WRKSRC}/electron/DEPS for NAN_VER
NAN_VER=			675cefebca42410733da8a454c8d9391fcebfbc2
# See ${WRKSRC}/electron/DEPS for SQUIRREL_MAC_VER
SQUIRREL_MAC_VER=		fffea30e4a339a7f7d69a3391314b72548d209bd
# See ${WRKSRC}/electron/DEPS for REACTIVEOBJC_VER
REACTIVEOBJC_VER=		74ab5baccc6f7202c8ac69a8d1e152c29dc1ea76
# See ${WRKSRC}/electron/DEPS for MANTLE_VER
MANTLE_VER=			2a8e2123a3931038179ee06105c9e6ec336b12ea
# See ${WRKSRC}/electron/DEPS for SPARKLE_VER
SPARKLE_VER=			79bc9e872948e47877e76f194cb0c8e0412b0b90
# See ${WRKSRC}/third_party/devtools-frontend/src/node_modules/esbuild/package.json
ESBUILD_VER=			0.28.2
# See ${WRKSRC}/third_party/typescript/linux-amd64/src/package.json
TYPESCRIPT_VER=			7.0.2

.include "Makefile.version"
.include <bsd.port.pre.mk>

.if ${PORT_OPTIONS:MHEIMDAL_BASE} && !exists(/usr/lib/libkrb5.so)
IGNORE=		you have selected HEIMDAL_BASE but do not have Heimdal installed in base
.endif

LLVM_DEFAULT=		22
BUILD_DEPENDS+=		clang${LLVM_DEFAULT}:devel/llvm${LLVM_DEFAULT}
BINARY_ALIAS+=		cpp=${LOCALBASE}/bin/clang-cpp${LLVM_DEFAULT} \
			cc=${LOCALBASE}/bin/clang${LLVM_DEFAULT} \
			c++=${LOCALBASE}/bin/clang++${LLVM_DEFAULT} \
			ar=${LOCALBASE}/bin/llvm-ar${LLVM_DEFAULT} \
			nm=${LOCALBASE}/bin/llvm-nm${LLVM_DEFAULT} \
			ld=${LOCALBASE}/bin/ld.lld${LLVM_DEFAULT}
CFLAGS+=		-Wno-error=implicit-function-declaration

.if ${ARCH} == "aarch64"
PLIST_SUB+=	AMD64="@comment "
FFMPEG_TARGET=	arm64
.else
BUILD_DEPENDS+=	nasm:devel/nasm
PLIST_SUB+=	AMD64=""
FFMPEG_TARGET=	x64
.endif

FFMPEG_BDIR=	${WRKSRC}/third_party/ffmpeg/build.${FFMPEG_TARGET}.freebsd/${FFMPEG_BRAND}
FFMPEG_CDIR=	${WRKSRC}/third_party/ffmpeg/chromium/config/${FFMPEG_BRAND}/freebsd/${FFMPEG_TARGET}

# TODO: -isystem, would be just as ugly as this approach, but more reliably
# build would fail without C_INCLUDE_PATH/CPLUS_INCLUDE_PATH env var set.
MAKE_ENV+=	C_INCLUDE_PATH=${LOCALBASE}/include \
		CPLUS_INCLUDE_PATH=${LOCALBASE}/include

# rust
MAKE_ENV+=	RUSTC_BOOTSTRAP=1
GN_ARGS+=	enable_rust=true \
		rust_sysroot_absolute="${LOCALBASE}"

# go
MAKE_ENV+=	GOCACHE=${WRKDIR}/go-cache

# python
# Don't create __pycache__ directory when executing python codes
# This is a workaround to avoid filesystem violations during poudriere build
MAKE_ENV+=	PYTHONDONTWRITEBYTECODE=1

# v8
# electron release tarball does not contain v8/..electron-patch-fingerprint.json
# generate fingerprint locally from electron and FreeBSD ports v8 patches
V8_FINGERPRINT_CMD=	\
		${CAT} ${WRKSRC}/electron/patches/v8/.patches \
			${WRKSRC}/electron/patches/v8/*.patch \
			${PATCHDIR}/patch-v8_* 2>/dev/null | \
		${SHA256} | ${CUT} -c 1-16
V8_EMBEDDER_STRING=	-electron.${V8_FINGERPRINT_CMD:sh}
CONFIGURE_ENV+=	ELECTRON_V8_EMBEDDER_STRING=${V8_EMBEDDER_STRING}
MAKE_ENV+=	ELECTRON_V8_EMBEDDER_STRING=${V8_EMBEDDER_STRING}

TEST_ENV+=	${MAKE_ENV} \
		ELECTRON_OUT_DIR=${BUILDTYPE} \
		LOCAL_GIT_DIRECTORY=${LOCALBASE} \
		DISABLE_CRASH_REPORTER_TESTS=1 \
		SENTRYCLI_SKIP_DOWNLOAD=1

ELECTRON_ARCH=	${ARCH:S/aarch64/arm64/:S/amd64/x64/}
GO_ARCH=	${ARCH:S/aarch64/arm64/:S/amd64/x64/}

pre-everything::
	@${ECHO_MSG}
	@${ECHO_MSG} "To build electron, you should have around 2GB of memory"
	@${ECHO_MSG} "and around ${WANTSPACE} of free disk space."
	@${ECHO_MSG}

pre-extract:
# Chromium source tarball is splitted into multiple fragments. Concatenate them
# into a single one and manually extract it into WRKDIR.
	@${CAT} ${DISTDIR}/${DIST_SUBDIR}/chromium-${CHROMIUM_VER}${EXTRACT_SUFX}.? > \
		${WRKDIR}/chromium-${CHROMIUM_VER}${EXTRACT_SUFX}
	@cd ${WRKDIR} && \
	${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} \
		chromium-${CHROMIUM_VER}${EXTRACT_SUFX} ${EXTRACT_AFTER_ARGS}

post-extract:
	# Move extracted sources to appropriate locations
	${MV} ${WRKDIR}/chromium-${CHROMIUM_VER} \
		${WRKSRC}
	${MV} ${WRKDIR}/${PORTNAME}-${ELECTRON_VER} \
		${WRKSRC}/electron
	${MV} ${WRKDIR}/${GH_PROJECT_nan}-${NAN_VER} \
		${WRKSRC}/third_party/nan
	${MV} ${WRKDIR}/${GH_PROJECT_node}-${NODE_VER} \
		${WRKSRC}/third_party/electron_node
	${MV} ${WRKDIR}/${GH_PROJECT_squirrel_mac}-${SQUIRREL_MAC_VER} \
		${WRKSRC}/third_party/squirrel.mac
	@${MKDIR} ${WRKSRC}/third_party/squirrel.mac/vendor
	${MV} ${WRKDIR}/${GH_PROJECT_reactiveobjc}-${REACTIVEOBJC_VER} \
		${WRKSRC}/third_party/squirrel.mac/vendor/ReactiveObjC
	${MV} ${WRKDIR}/${GH_PROJECT_mantle}-${MANTLE_VER} \
		${WRKSRC}/third_party/squirrel.mac/vendor/Mantle
	${MV} ${WRKDIR}/${GH_PROJECT_sparkle}-${SPARKLE_VER} \
		${WRKSRC}/third_party/squirrel.mac/vendor/Sparkle
	@${MKDIR} ${WRKSRC}/esbuild
	${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} \
		${DISTDIR}/${DIST_SUBDIR}/esbuild-freebsd-${GO_ARCH}-${ESBUILD_VER}.tgz \
		${EXTRACT_AFTER_ARGS} --strip-components 1 -C ${WRKSRC}/esbuild
	@${MKDIR} ${WRKSRC}/typescript
	${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} \
		${DISTDIR}/${DIST_SUBDIR}/typescript-freebsd-${GO_ARCH}-${TYPESCRIPT_VER}.tgz \
		${EXTRACT_AFTER_ARGS} --strip-components 1 -C ${WRKSRC}/typescript
	# Create python wrapper for disabling system python packages
	@${PRINTF} '#!/bin/sh\nexec ${PYTHON_CMD} -S "$$@"\n' > ${WRKDIR}/python3-S
	@${CHMOD} +x ${WRKDIR}/python3-S

pre-patch:
	${SH} ${FILESDIR}/apply-electron-patches.sh ${WRKSRC}
.ifdef MAINTAINER_MODE
	${FIND} ${WRKSRC} -type f -name '*.orig' -print -delete
	${FIND} ${WRKSRC} -type f -name '*~' -print -delete
.endif


.ifndef MAINTAINER_MODE
post-patch:
	@${REINPLACE_CMD} -e 's|/usr/bin/dbus-daemon|${LOCALBASE}/bin/dbus-daemon|' \
		${WRKSRC}/electron/spec/api-app.spec.ts
.endif

pre-configure:
	# We used to remove bundled libraries to be sure that chromium uses
	# system libraries and not shipped ones.
	# cd ${WRKSRC} && ${PYTHON_CMD} \
	#./build/linux/unbundle/remove_bundled_libraries.py [list of preserved]
	cd ${WRKSRC} && \
	${SETENV} ${CONFIGURE_ENV} ${PYTHON_CMD} \
		./build/linux/unbundle/replace_gn_files.py --system-libraries \
		dav1d flac fontconfig harfbuzz libdrm libpng \
		libusb libwebp libxml libxslt openh264 opus || ${FALSE}
	# Chromium uses an unreleased version of FFmpeg, so configure it
	cd ${WRKSRC}/media/ffmpeg && \
	${PYTHON_CMD} scripts/build_ffmpeg.py freebsd ${FFMPEG_TARGET} \
		--config-only --branding=${FFMPEG_BRAND}
	cd ${FFMPEG_BDIR} && ${GMAKE} ffversion.h
	@${MKDIR} ${FFMPEG_CDIR}
.for _e in config.h config.asm config_components.asm config_components.h libavcodec libavformat libavutil
	-${CP} -pR ${FFMPEG_BDIR}/${_e} ${FFMPEG_CDIR}
.endfor
	touch ${WRKDIR}/pulseaudio-${PULSEV}/src/pulse/version.h
	@${REINPLACE_CMD} -e 's|$${LOCALBASE}|${LOCALBASE}|g; s|$${MODCLANG_VERSION}|${LLVM_DEFAULT}|g' \
		${WRKSRC}/build/config/rust.gni \
		${WRKSRC}/build/linux/strip_binary.gni \
		${WRKSRC}/build/rust/rust_bindgen.gni \
		${WRKSRC}/build/rust/rust_bindgen_generator.gni \
		${WRKSRC}/v8/BUILD.gn

do-configure:
	# GN generator bootstrapping and generating ninja files
	cd ${WRKSRC} && \
	${SETENV} ${CONFIGURE_ENV} CC=${CC} CXX=${CXX} LD=${CXX} \
		READELF=${READELF} AR=${AR} NM=${NM} ${PYTHON_CMD} \
		./tools/gn/bootstrap/bootstrap.py ${GN_BOOTSTRAP_FLAGS}
	cd ${WRKSRC} && \
	${SETENV} ${CONFIGURE_ENV} ./out/${BUILDTYPE}/gn gen out/${BUILDTYPE} \
		--args='import("//electron/build/args/${GN_FILE}") ${GN_ARGS}'

	# Make GN available to python scripts called during build
	${LN} -sf ${WRKSRC}/out/${BUILDTYPE}/gn ${WRKDIR}/.bin
	${LN} -sf ${WRKSRC}/out/${BUILDTYPE}/gn ${WRKSRC}/buildtools/linux64/gn

	# Setup nodejs dependency
	@${MKDIR} ${WRKSRC}/third_party/node/freebsd/node-freebsd/bin
	${LN} -sf ${LOCALBASE}/bin/node \
		${WRKSRC}/third_party/node/freebsd/node-freebsd/bin/node

	# Setup rustc dependency
	@${MKDIR} ${WRKSRC}/third_party/rust-toolchain/bin
	${LN} -sf ${LOCALBASE}/bin/rustc \
		${WRKSRC}/third_party/rust-toolchain/bin/rustc

	# Setup tsc dependency
	${CP} ${WRKSRC}/typescript/lib/tsc \
		${WRKSRC}/third_party/typescript/linux-amd64/src/lib/tsc

	# Setup esbuild dependency
	${LN} -sf ${WRKSRC}/esbuild/bin/esbuild \
		${WRKSRC}/third_party/devtools-frontend/src/third_party/esbuild/esbuild

	# Setup gperf dependency
	${LN} -sf ${LOCALBASE}/bin/gperf \
		${WRKSRC}/third_party/gperf/cipd/bin/gperf

	# Setup buildtools/freebsd
	@${MKDIR} ${WRKSRC}/buildtools/freebsd
	${LN} -sf ${WRKSRC}/buildtools/linux64/clang-format \
		${WRKSRC}/buildtools/freebsd
	${LN} -sf ${WRKSRC}/out/${BUILDTYPE}/gn ${WRKSRC}/buildtools/freebsd
	${LN} -sf /usr/bin/strip ${WRKSRC}/buildtools/freebsd/strip

post-build:
	cd ${WRKSRC} && \
	${SETENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${POST_BUILD_TARGETS}

post-build-DIST-on:
	cd ${WRKSRC} && \
	${SETENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${POST_BUILD_DIST_TARGETS}
	cd ${WRKSRC}/out/${BUILDTYPE} && \
	${CP} chromedriver.zip chromedriver-v${ELECTRON_VER}-freebsd-${ELECTRON_ARCH}.zip && \
	${CP} dist.zip electron-v${ELECTRON_VER}-freebsd-${ELECTRON_ARCH}.zip && \
	${CP} mksnapshot.zip mksnapshot-v${ELECTRON_VER}-freebsd-${ELECTRON_ARCH}.zip && \
	${SHA256} -r *-v${ELECTRON_VER}-freebsd-*.zip | ${SED} -e 's/ / */' > SHASUMS256.txt

do-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
.for f in electron mksnapshot v8_context_snapshot_generator
	${INSTALL_PROGRAM} ${WRKSRC}/out/${BUILDTYPE}/${f} ${STAGEDIR}${DATADIR}
.endfor
.for f in libffmpeg.so libvk_swiftshader.so
	${INSTALL_LIB} ${WRKSRC}/out/${BUILDTYPE}/${f} ${STAGEDIR}${DATADIR}
.endfor
	${INSTALL_LIB} ${WRKSRC}/out/${BUILDTYPE}/libvulkan.so.1 \
		${STAGEDIR}${DATADIR}/libvulkan.so
.for f in LICENSE LICENSES.chromium.html snapshot_blob.bin v8_context_snapshot.bin version vk_swiftshader_icd.json
	${INSTALL_DATA} ${WRKSRC}/out/${BUILDTYPE}/${f} ${STAGEDIR}${DATADIR}
.endfor
.for f in chrome_100_percent.pak chrome_200_percent.pak resources.pak
	${INSTALL_DATA} ${WRKSRC}/out/${BUILDTYPE}/${f} ${STAGEDIR}${DATADIR}
.endfor
	@${MKDIR} ${STAGEDIR}${DATADIR}/locales
	${INSTALL_DATA} ${WRKSRC}/out/${BUILDTYPE}/locales/*.pak \
		${STAGEDIR}${DATADIR}/locales
	@${MKDIR} ${STAGEDIR}${DATADIR}/resources
.for f in default_app.asar
	${INSTALL_DATA} ${WRKSRC}/out/${BUILDTYPE}/resources/${f} \
		${STAGEDIR}${DATADIR}/resources
.endfor
	cd ${WRKSRC}/out/${BUILDTYPE}/gen && \
	${COPYTREE_SHARE} node_headers ${STAGEDIR}${DATADIR}
	cd ${WRKSRC}/out/${BUILDTYPE} && \
	${COPYTREE_SHARE} gen/electron/buildflags ${STAGEDIR}${DATADIR}
	cd ${WRKSRC}/out/${BUILDTYPE} && \
	${COPYTREE_SHARE} gen/electron/tsc ${STAGEDIR}${DATADIR}
	cd ${WRKSRC}/out/${BUILDTYPE} && \
	${COPYTREE_SHARE} gen/v8/embedded.S ${STAGEDIR}${DATADIR}
	${RLN} ${STAGEDIR}${DATADIR}/electron \
		${STAGEDIR}${PREFIX}/bin/electron${PKGNAMESUFFIX}
	# clean up garbages installed into STAGEDIR during build phase
	@${RM} -r ${STAGEDIR}${WRKDIR}
	@${FIND} ${STAGEDIR} -type d -empty -delete

post-install-DIST-on:
	@${MKDIR} ${STAGEDIR}${DATADIR}/releases
	${INSTALL_DATA} ${WRKSRC}/out/${BUILDTYPE}/SHASUMS256.txt \
		${STAGEDIR}${DATADIR}/releases
	${INSTALL_DATA} ${WRKSRC}/out/${BUILDTYPE}/*-v${ELECTRON_VER}-freebsd-*.zip \
		${STAGEDIR}${DATADIR}/releases

post-install-DRIVER-on:
	${INSTALL_PROGRAM} ${WRKSRC}/out/${BUILDTYPE}/chromedriver.unstripped \
		${STAGEDIR}${DATADIR}/chromedriver

pre-test:
	${CP} ${LOCALBASE}/bin/sentry-cli \
		${WRKSRC}/electron/node_modules/@sentry/cli

do-test:
	cd ${WRKSRC}/electron && \
	${SETENV} ${TEST_ENV} yarn run test -- --ci

.include <bsd.port.post.mk>
