# We follow the stable channel on https://chromiumdash.appspot.com/releases?platform=Linux
# Latest stable version API: https://chromiumdash.appspot.com/fetch_releases?channel=Stable&platform=Linux&num=1&offset=0
# V8 is mirrored at https://github.com/v8/v8 (use a specific release tag, not lkgr which is a dynamic ref)
# Browse current stable branch: https://chromium.googlesource.com/v8/v8/+/refs/heads/15.9-lkgr

PORTNAME=	v8
PORTVERSION=	15.9.128.73
PORTREVISION=	1
CATEGORIES=	lang

MAINTAINER=	delphij@FreeBSD.org
COMMENT=	Open source JavaScript engine by Google
WWW=		https://v8.dev/

LICENSE=	APACHE20 BSD3CLAUSE MIT UNICODE30
LICENSE_COMB=	multi
LICENSE_NAME_UNICODE30=	Unicode License v3
LICENSE_FILE_BSD3CLAUSE=	${WRKSRC}/LICENSE
LICENSE_FILE_UNICODE30=	${WRKSRC_crate_icu_calendar}/LICENSE
LICENSE_PERMS_UNICODE30=	dist-mirror dist-sell pkg-mirror pkg-sell \
				auto-accept

ONLY_FOR_ARCHS=	aarch64 amd64 i386

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}Jinja2>=0:devel/py-Jinja2@${PY_FLAVOR}

# capped:   V8's own defaults, as in Chromium: pointer compression, which
#           limits the JavaScript heap of a process to 4 GB, and the sandbox.
# uncapped: neither, as Node.js expects; the libraries go into lib/v8-uncapped,
#           found through v8_uncapped.pc and the other *_uncapped.pc files.
# The public headers, which both share, are installed by lang/v8-headers,
# built from this Makefile with _V8_FLAVOR=headers.  Only v8-gn.h, which
# records the build configuration, is installed by each flavor.  pkg-config(1)
# points embedders to the v8-gn.h of theirs; v8config.h includes that of capped
# for those that do not use it.
.if !defined(_V8_FLAVOR)
FLAVORS=		capped uncapped
uncapped_PKGNAMESUFFIX=	-uncapped
.endif

USES=		cpe python:build
CPE_VENDOR=	google
USE_GITHUB=	yes
GH_ACCOUNT=	v8
GH_PROJECT=	v8

# FLAVOR gets its default only in bsd.port.mk, too late for the conditionals
.if !defined(_V8_FLAVOR)
.  if empty(FLAVOR)
_V8_FLAVOR=	${FLAVORS:[1]}
.  else
_V8_FLAVOR=	${FLAVOR}
.  endif
.endif

# Each package conflicts with its counterpart of lang/v8-beta
CONFLICTS_INSTALL=	v8-beta${PKGNAMESUFFIX}

.if ${_V8_FLAVOR} != headers
OPTIONS_DEFINE=		GOOGLE_ZLIB
OPTIONS_DEFAULT=	GOOGLE_ZLIB
OPTIONS_SUB=		yes
GOOGLE_ZLIB_DESC=	Use Chromium's faster zlib instead of the system one
.endif

# Sub-dependency commit hashes from DEPS at tag ${PORTVERSION}
ABSL_REV=			d8ad4495323e7b20443e7129fcbfd7ee78282818
BUILD_REV=			af992619fc48cb7f698662654d15080a774b5bf1
BUILDTOOLS_REV=			a9c58ac990557a29176bbaeef7577b196c38a950
LLVM_LIBC_REV=			885e2a900ba002ef0ba7b4757da90b0f3aa309e8
MOZILLA_TESTS_REV=		f6c578a10ea707b1a8ab0b88943fe5115ce2b9be
PARTITION_ALLOC_REV=		cf4e6581d2404fdd11b903ca1e7c3e04e679751b
TEST262_REV=			d53ebc8b1931d9f1541e43d59650776e4b766248
ZLIB_REV=			ec453dc9abac1ddf39ced752e72a7a80dcda1d91

.include <bsd.port.options.mk>

.if ${_V8_FLAVOR} == headers
COMMENT=	Header files of the V8 JavaScript engine
LICENSE=	BSD3CLAUSE
LICENSE_COMB=	single
NO_ARCH=	yes
NO_BUILD=	yes
# The patches are for the build, which lang/v8-headers does not do, but for
# the one to an installed header
PATCHDIR=	${WRKDIR}/no-patches
EXTRA_PATCHES=	${FILESDIR}/patch-include_v8config.h
.else
BUILD_DEPENDS+=	binutils>=0:devel/binutils \
		gn:devel/gn \
		${LOCALBASE}/include/dragonbox/dragonbox.h:math/dragonbox \
		${LOCALBASE}/include/fast_float/fast_float.h:math/fast_float \
		${LOCALBASE}/include/fp16.h:devel/fp16 \
		${LOCALBASE}/include/gtest/gtest_prod.h:devel/googletest \
		${LOCALBASE}/include/hwy/highway.h:devel/highway
LIB_DEPENDS=	libicuuc.so:devel/icu \
		libsimdutf.so:converters/simdutf
RUN_DEPENDS=	v8-headers>=${PORTVERSION}:lang/v8-headers

USES+=		cargo compiler:c++20-lang llvm:min=20,build ninja pkgconfig ssl
GH_TUPLE=	chromium-full-mirror:chromium_src_third_party_abseil-cpp:${ABSL_REV}:absl/third_party/abseil-cpp \
		chromium-full-mirror:chromium_src_build:${BUILD_REV}:build/build \
		chromium-full-mirror:chromium_src_buildtools:${BUILDTOOLS_REV}:buildtools/buildtools \
		chromium-full-mirror:external_github.com_llvm_llvm-project_libc:${LLVM_LIBC_REV}:llvm_libc/third_party/llvm-libc/src \
		chromium-full-mirror:chromium_src_base_allocator_partition_allocator:${PARTITION_ALLOC_REV}:partition_alloc/third_party/partition_alloc \
		chromium-full-mirror:chromium_src_third_party_zlib:${ZLIB_REV}:zlib/third_party/zlib \
		chromium-full-mirror:v8_deps_third_party_mozilla-tests:${MOZILLA_TESTS_REV}:mozilla/test/mozilla/data \
		tc39:test262:${TEST262_REV}:test262/test/test262/data
USE_LDCONFIG=	yes

# Temporal is implemented by the temporal_capi Rust crate.  GN can only build
# it with the Chromium Rust toolchain, so build it with cargo as a static
# library, through a small wrapper crate, and have GN link that.  CARGO_CRATES
# follows chromium_crates_io/Cargo.lock in chromium/src/third_party/rust at
# the revision pinned in DEPS.
CARGO_VENDOR_DIR=	${WRKDIR}/cargo-crates

MAKE_ARGS=	-C \
		out/Release
# The forwarding headers of dragonbox, fast_float, fp16 and gtest_prod.h
# include the headers from ports, which GN passes no include path for.  As in
# www/chromium; searched after all -I, so bundled headers take precedence.
MAKE_ENV+=	C_INCLUDE_PATH=${LOCALBASE}/include \
		CPLUS_INCLUDE_PATH=${LOCALBASE}/include

BINARY_ALIAS=	python3=${PYTHON_CMD}
SUB_FILES=	v8.pc v8_libbase.pc v8_libplatform.pc
SUB_LIST+=	GNDIR=${_GNDIR} \
		LIBDIR=${_LIBDIR} \
		PORTVERSION=${PORTVERSION} \
		RPATH=${_RPATH} \
		SUFFIX=${_SUFFIX} \
		TYPED_ARRAY_MAX_SIZE_IN_HEAP=${_TA_HEAP_MAX}
PLIST_SUB+=	GNDIR=${_GNDIR} \
		LIBDIR=${_LIBDIR} \
		SUFFIX=${_SUFFIX}

CARGO_SRC_SUBDIR=	third_party/rust/temporal_capi
TEMPORAL_CAPI_DIR=	${CARGO_VENDOR_DIR}/${CARGO_CRATES:Mtemporal_capi-[0-9]*}
TEMPORAL_CAPI_LIB=	${WRKDIR}/libv8_temporal.a

# Run "gn args --list out/Release" for all variables.
# Some parts don't have use_system_* flag, and can be turned on/off by using
# replace_gn_files.py script, some parts just turned on/off for target host
# OS "target_os == is_bsd", like libusb, libpci.
# GN calls the compiler by its full path: with WITH_CCACHE_BUILD, it must be
# told about ccache (CCACHE_BIN, empty otherwise).
GN_ARGS+=	cc_wrapper="${CCACHE_BIN}" \
		clang_base_path="${LLVM_PREFIX}" \
		clang_use_chrome_plugins=false \
		clang_version="${LLVM_VERSION}" \
		enable_rust=false \
		extra_cxxflags="${CXXFLAGS}" \
		extra_ldflags="${LDFLAGS} -Wl,--icf=none" \
		icu_use_data_file=false \
		is_clang=true \
		is_component_build=true \
		is_debug=false \
		treat_warnings_as_errors=false \
		use_aura=true \
		use_glib=false \
		use_lld=true \
		use_custom_libcxx=false \
		use_custom_libcxx_for_host=false \
		v8_enable_ecma402_icu4x=false \
		v8_enable_temporal_systemicu=true \
		v8_generate_external_defines_header=true \
		v8_metagen_libclang_bindings_dir="${LLVM_PREFIX}/lib/${PYTHON_VERSION}/site-packages" \
		v8_metagen_libclang_so="${LLVM_PREFIX}/lib/libclang.so" \
		v8_use_external_startup_data=false
# Seed the hashes of array-index-like keys too, against hash flooding with
# crafted input, as Node.js does (nodejs/node@089d6c77e7e6).  This changes the
# read-only heap, whose layout capped compiles in: see regenerate-static-roots.
GN_ARGS+=	v8_enable_seeded_array_index_hash=true

_V8_LIBS=	third_party_abseil-cpp_absl v8 v8_libbase v8_libplatform
_V8_OUTDIR=	${WRKSRC}/out/Release
# Bundled libraries replaced by ports: only their build files are needed.
# GN is limited to the targets built (--root-pattern), so that it does not
# load the build files of the tests, nor those of their dependencies.
_SYSTEM_DIRS=	boringssl dragonbox fast_float fp16 highway/src icu simdutf

# V8's JIT maps its code range read+write+execute and has no W^X mode usable
# on FreeBSD, so isolate creation aborts when kern.elf64.allow_wx=0
# (PR 271838).  The kernel reads wxneeded from the main executable only, so
# consumers embedding libv8 must mark their own binaries the same way.
ELF_FEATURES=	+wxneeded:out/Release/d8
USES+=		elfctl
# d8 runs the tests (in test/) of either flavor; only capped installs it
_TEST_ARGS=	--outdir=out/Release --progress=mono -j${MAKE_JOBS_NUMBER}
_TEST_SUITES=	debugger inspector intl message mjsunit mozilla test262 webkit

# Major version of third_party/icu in DEPS; see pre-test
_BUNDLED_ICU_MAJOR=	78
_OLD_ICU_COOKIE=	${WRKDIR}/.test-old-icu_done

.  if ${_V8_FLAVOR} == capped
ALL_TARGET=	d8 mkgrokdump mksnapshot v8_shell
_GN_ROOTS=	//:d8 //:mksnapshot //:mkgrokdump_for_tests //:v8_shell
_TEST_SUITES+=	mkgrokdump
ELF_FEATURES+=	+wxneeded:out/Release/mkgrokdump +wxneeded:out/Release/mksnapshot \
		+wxneeded:out/Release/v8_shell
PLIST_SUB+=	BINARIES=""
_GNDIR=		v8-capped
_LIBDIR=	lib
_RPATH=
_SUFFIX=
# V8's default
_TA_HEAP_MAX=	64
.  else
ALL_TARGET=	d8
_GN_ROOTS=	//:d8
# The rest as in Node.js's own build of V8 (config.gypi): promise hooks back
# async_hooks, and Node.js builds its startup snapshot without extensible RO.
# The inspector of Node.js still calls into JS from API interrupts, which V8
# checks only when not build_with_node (nodejs/node#65028).
GN_ARGS+=	v8_disallow_js_in_api_interrupts_is_checked=false \
		v8_enable_extensible_ro_snapshot=false \
		v8_enable_javascript_promise_hooks=true \
		v8_enable_object_print=true \
		v8_enable_pointer_compression=false \
		v8_enable_wasm_simd256_revec=true \
		v8_promise_internal_field_count=1 \
		v8_use_siphash=true
# Except that typed arrays are never kept in the JavaScript heap, as in Deno
# (www/deno), whose FFI hands their memory to native code, which a moving GC
# would pull from under it.  For Node.js, it only means that small ones are
# allocated outside the heap.  The value is given to consumers as the variable
# typed_array_max_size_in_heap of v8_uncapped.pc.
#
# To revisit if another consumer than www/deno appears: V8 and Node.js use 64,
# which keeps typed arrays of up to 64 bytes in the heap, so cheaper to make.
# Deno is compiled for this value (its FFI asserts it is 0, and it hands V8
# buffers of that size to copy typed arrays into, which a V8 built with 64
# aborts on): it needs its own flavor, then.  This value also makes
# test/inspector/debugger/debug-evaluate-no-side-effect-builtins fail, as
# expected (files/patch-test_inspector_inspector.status).
_TA_HEAP_MAX=	0
GN_ARGS+=	v8_typed_array_max_size_in_heap=${_TA_HEAP_MAX}
PLIST_SUB+=	BINARIES="@comment "
_GNDIR=		v8-uncapped
# Same library names as capped, so a directory of their own, found by the
# run path that v8_uncapped.pc gives to consumers
_LIBDIR=	lib/v8-uncapped
_RPATH=		-Wl,-rpath,${PREFIX}/${_LIBDIR}
_SUFFIX=	_uncapped
.  endif
# For make test only; GN reads the build files of these roots alone
_GN_ROOTS+=	//:inspector_for_tests

.  if ${PORT_OPTIONS:MGOOGLE_ZLIB}
_V8_LIBS+=	chrome_zlib
.  endif

# PartitionAlloc, which V8 enables by default with pointer compression (64-bit
# capped only), replaces malloc() and reserves the lowest 4 GB of the address
# space, which the sandbox needs to run in its secure mode (zero segment).
.  if ${_V8_FLAVOR} == capped && ${ARCH} != i386
PLIST_SUB+=	PARTITION_ALLOC=""
_V8_LIBS+=	third_party_partition_alloc_src_partition_alloc_allocator_base \
		third_party_partition_alloc_src_partition_alloc_allocator_core \
		third_party_partition_alloc_src_partition_alloc_allocator_shim
.  else
PLIST_SUB+=	PARTITION_ALLOC="@comment "
.  endif
.endif

# GH_TUPLE group:path-on-chromium.googlesource.com pairs.  The distfiles come
# from the unofficial chromium-full-mirror on GitHub and are compared against
# chromium.googlesource.com by verify-mirror.  FETCH_ENV is deliberately not
# used there, as it disables TLS certificate verification.
_GS_DEPS=		absl:chromium/src/third_party/abseil-cpp \
			build:chromium/src/build \
			buildtools:chromium/src/buildtools \
			partition_alloc:chromium/src/base/allocator/partition_allocator \
			zlib:chromium/src/third_party/zlib \
			llvm_libc:external/github.com/llvm/llvm-project/libc \
			mozilla:v8/deps/third_party/mozilla-tests
_GS_SITE=		https://chromium.googlesource.com
_GS_VERIFY=		${WRKDIR}/.verify-mirror

# "make makesum" fetches with these two set; hook the verification in there so
# that distinfo can not be regenerated without it.
.if defined(NO_CHECKSUM) && defined(DISABLE_SIZE) && ${_V8_FLAVOR} != headers
post-fetch: verify-mirror
.endif

verify-mirror:
	@${ECHO_MSG} "===>  Verifying chromium-full-mirror distfiles against ${_GS_SITE}"
.for group in \
	${GH_TUPLE:Mchromium-full-mirror\:*:C/^[^:]*:[^:]*:[^:]*:([^\/]*)\/.*/\1/}
.  if empty(_GS_DEPS:M${group}\:*)
	@${ECHO_MSG} "===>  ${group} is fetched from chromium-full-mirror but missing from _GS_DEPS"
	@${FALSE}
.  endif
.endfor
.for dep in ${_GS_DEPS}
	@${RM} -r ${_GS_VERIFY}
	@${MKDIR} ${_GS_VERIFY}/googlesource ${_GS_VERIFY}/mirror
	@${FETCH_CMD} -q \
		-o ${_GS_VERIFY}/googlesource.tar.gz \
		${_GS_SITE}/${dep:C/^[^:]*://}/+archive/${GH_TAGNAME_${dep:C/:.*//}}.tar.gz
	@${TAR} -xf ${_GS_VERIFY}/googlesource.tar.gz \
		-C ${_GS_VERIFY}/googlesource
	@${TAR} -xf ${_DISTDIR}/${DISTFILE_${dep:C/:.*//}} --strip-components 1 \
		-C ${_GS_VERIFY}/mirror
	@cd ${_GS_VERIFY}/googlesource && ${FIND} . ! -type l -exec ${STAT} -f '%HT %Lp %N' {} + | \
		LC_ALL=C ${SORT} > ${_GS_VERIFY}/googlesource.list
	@cd ${_GS_VERIFY}/mirror && ${FIND} . ! -type l -exec ${STAT} -f '%HT %Lp %N' {} + | \
		LC_ALL=C ${SORT} > ${_GS_VERIFY}/mirror.list
	@if ! ${DIFF} -u ${_GS_VERIFY}/googlesource.list ${_GS_VERIFY}/mirror.list || \
		! ${DIFF} -r --no-dereference ${_GS_DIFF_ARGS_${dep:C/:.*//}} ${_GS_VERIFY}/googlesource ${_GS_VERIFY}/mirror; then \
		${ECHO_MSG} "===>  MISMATCH: ${DISTFILE_${dep:C/:.*//}} differs from ${_GS_SITE}/${dep:C/^[^:]*://}"; \
		${ECHO_MSG} "===>  Do NOT update distinfo or commit."; \
		${FALSE}; \
	fi
	@${ECHO_MSG} "=> ${dep:C/:.*//} ${GH_TAGNAME_${dep:C/:.*//}} identical"
.endfor
	@${RM} -r ${_GS_VERIFY}
	@${ECHO_MSG} "===>  verify-mirror: all ${_GS_DEPS:[#]} mirrored distfiles match ${_GS_SITE}"

.if ${_V8_FLAVOR} == headers
# The exported protocol types, included by v8-inspector-protocol.h, are
# generated from the protocol definition by a script
pre-install:
	@${MKDIR} ${WRKDIR}/gen/include ${WRKDIR}/gen/src/inspector
	@cd ${WRKSRC} && ${PYTHON_CMD} \
	    third_party/inspector_protocol/code_generator.py \
	    --config src/inspector/inspector_protocol_config.json \
	    --config_value protocol.path=include/js_protocol.pdl \
	    --inspector_protocol_dir third_party/inspector_protocol \
	    --jinja_dir third_party \
	    --output_base ${WRKDIR}/gen/src/inspector

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/include/cppgc ${STAGEDIR}${PREFIX}/include/inspector \
	    ${STAGEDIR}${PREFIX}/include/libplatform
	${INSTALL_DATA} ${WRKSRC}/include/*.h ${WRKSRC}/include/js_protocol.pdl \
	    ${STAGEDIR}${PREFIX}/include/
	${INSTALL_DATA} ${WRKDIR}/gen/include/inspector/*.h \
	    ${STAGEDIR}${PREFIX}/include/inspector/
	cd ${WRKSRC}/include/cppgc && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/include/cppgc '-name *\.h'
	${INSTALL_DATA} ${WRKSRC}/include/libplatform/*.h ${STAGEDIR}${PREFIX}/include/libplatform/
.else
post-extract:
	@${MKDIR} ${CARGO_WRKSRC}/src
	@${CP} ${FILESDIR}/temporal_capi-Cargo.toml ${CARGO_CARGOTOML}
	@${CP} ${FILESDIR}/temporal_capi-Cargo.lock ${CARGO_CARGOLOCK}
	@${CP} ${FILESDIR}/temporal_capi-lib.rs ${CARGO_WRKSRC}/src/lib.rs

post-patch:
# https://github.com/klzgrad/naiveproxy/blob/master/src/build/config/gclient_args.gni
	@${ECHO_CMD} 'checkout_google_benchmark = false' > ${WRKSRC}/build/config/gclient_args.gni
	@${SED} -e 's|%%TEMPORAL_CAPI_DIR%%|${TEMPORAL_CAPI_DIR}|' \
		-e 's|%%TEMPORAL_CAPI_LIB%%|${TEMPORAL_CAPI_LIB}|' \
		${FILESDIR}/temporal_capi-BUILD.gn.in > ${CARGO_WRKSRC}/BUILD.gn

# Use libraries from ports and create needed directory
pre-configure:
	@${MKDIR} ${_SYSTEM_DIRS:S|^|${WRKSRC}/third_party/|}
	@${CP} ${FILESDIR}/boringssl-BUILD.gn \
	    ${WRKSRC}/third_party/boringssl/BUILD.gn
	@${CP} ${FILESDIR}/dragonbox-BUILD.gn \
	    ${WRKSRC}/third_party/dragonbox/BUILD.gn
	@${CP} ${FILESDIR}/fast_float-BUILD.gn \
	    ${WRKSRC}/third_party/fast_float/BUILD.gn
	@${CP} ${FILESDIR}/fp16-BUILD.gn ${WRKSRC}/third_party/fp16/BUILD.gn
	@${CP} ${FILESDIR}/highway-hwy.gni ${WRKSRC}/third_party/highway/src/hwy.gni
	@${CP} ${FILESDIR}/icu-config.gni ${WRKSRC}/third_party/icu/config.gni
.  for lib in highway icu simdutf
	@${CP} ${WRKSRC}/build/linux/unbundle/${lib}.gn \
	    ${WRKSRC}/third_party/${lib}/BUILD.gn
.  endfor
	@${MKDIR} ${_V8_OUTDIR}/gen/shim_headers/icui18n_shim/third_party/icu/source/i18n/unicode \
		${_V8_OUTDIR}/gen/shim_headers/icuuc_shim/third_party/icu/source/common/unicode \
		${_V8_OUTDIR}/gen/include
	@${CP} -R ${LOCALBASE}/include/unicode ${_V8_OUTDIR}/gen/include/unicode

pre-configure-GOOGLE_ZLIB-off:
	@${CP} ${WRKSRC}/build/linux/unbundle/zlib.gn \
	    ${WRKSRC}/third_party/zlib/BUILD.gn
# Keep only the wrappers in google/, so that no bundled header can be used
	@${FIND} ${WRKSRC}/third_party/zlib -maxdepth 1 -type f \
	    \( -name '*.c' -o -name '*.h' \) -delete

do-configure:
	@cd ${WRKSRC} && ${SETENV} ${CONFIGURE_ENV} gn gen out/Release \
	    --args='${GN_ARGS}' ${_GN_ROOTS:S|^|--root-pattern=|}

pre-build:
	@${CARGO_CARGO_RUN} build \
		--manifest-path ${CARGO_CARGOTOML} \
		--verbose \
		--verbose \
		${CARGO_BUILD_ARGS}
	${CP} ${CARGO_TARGET_DIR}/*/libv8_temporal.a ${TEMPORAL_CAPI_LIB}

# The tests in extra-patch-test-old-icu expect the data of the ICU V8 bundles;
# let them fail with an older devel/icu only
pre-test:
	@if [ ! -f ${_OLD_ICU_COOKIE} ] && [ $$(${AWK} \
	    '$$2 == "U_ICU_VERSION_MAJOR_NUM" { print $$3 }' \
	    ${LOCALBASE}/include/unicode/uvernum.h) -lt ${_BUNDLED_ICU_MAJOR} ]; then \
		${PATCH} -d ${PATCH_WRKSRC} ${PATCH_ARGS} \
		    < ${FILESDIR}/extra-patch-test-old-icu && \
		${TOUCH} ${_OLD_ICU_COOKIE}; \
	fi

# inspector-test, which the inspector suite runs, is built for it only
do-test:
	@${SETENV} ${MAKE_ENV} ${NINJA_CMD} -C ${_V8_OUTDIR} inspector-test
	@${ELFCTL} -e +wxneeded ${_V8_OUTDIR}/inspector-test
	@cd ${WRKSRC} && ${PYTHON_CMD} tools/run-tests.py ${_TEST_ARGS} \
	    ${_TEST_SUITES}

# For the maintainer: with pointer compression, V8 compiles in the addresses of
# its read-only objects (static roots) from static-roots.h, which upstream
# generates for its default configuration only.  When mksnapshot aborts with
# "Read-only heap layout changed", rewrite the patch for ours with a mksnapshot
# built without static roots, as tools/dev/gen-static-roots.py does.  If the
# patch no longer applies, remove it first.
_STATIC_ROOTS_H=	src/gen/intl-wasm/static-roots.h
_STATIC_ROOTS_PATCH=	${FILESDIR}/patch-static-roots-seeded-hash
_STATIC_ROOTS_WHY=	With pointer compression, V8 compiles in the addresses\
			of its read-only objects from static-roots.h, generated\
			upstream for the default configuration of V8.  The seeded\
			array-index hashes enlarge the hash seed among them, and\
			mksnapshot aborts, as the layout no longer matches.\
			Generated by "make regenerate-static-roots".
.  if ${_V8_FLAVOR} == capped
regenerate-static-roots: configure pre-build
	cd ${WRKSRC} && ${SETENV} ${CONFIGURE_ENV} gn gen out/static-roots \
	    --args='${GN_ARGS} v8_enable_static_roots=false v8_enable_static_roots_generation=true' \
	    --root-pattern=//:mksnapshot
	${SETENV} ${MAKE_ENV} ${NINJA_CMD} -C ${WRKSRC}/out/static-roots mksnapshot
	${WRKSRC}/out/static-roots/mksnapshot \
	    --static-roots-src ${WRKDIR}/static-roots.h
	[ -f ${WRKSRC}/${_STATIC_ROOTS_H}.orig ] || \
	    ${CP} ${WRKSRC}/${_STATIC_ROOTS_H} ${WRKSRC}/${_STATIC_ROOTS_H}.orig
	${ECHO_CMD} '${_STATIC_ROOTS_WHY}' | ${FMT} 72 76 > ${WRKDIR}/static-roots.patch
	${ECHO_CMD} >> ${WRKDIR}/static-roots.patch
	${DIFF} -u -L ${_STATIC_ROOTS_H} -L ${_STATIC_ROOTS_H} \
	    ${WRKSRC}/${_STATIC_ROOTS_H}.orig ${WRKDIR}/static-roots.h \
	    >> ${WRKDIR}/static-roots.patch || [ $$? -eq 1 ]
	${MV} ${WRKDIR}/static-roots.patch ${_STATIC_ROOTS_PATCH}
.  endif

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/include/${_GNDIR} ${STAGEDIR}${PREFIX}/${_LIBDIR}
.  if ${_V8_FLAVOR} == capped
.    for prog in d8 mkgrokdump mksnapshot v8_shell
	${INSTALL_PROGRAM} ${_V8_OUTDIR}/${prog} ${STAGEDIR}${PREFIX}/bin/${prog}
.    endfor
.  endif
.  for lib in ${_V8_LIBS}
	${INSTALL_LIB} ${_V8_OUTDIR}/lib${lib}.so ${STAGEDIR}${PREFIX}/${_LIBDIR}/
.  endfor
# Whether deprecated API is flagged or hidden is up to each consumer, not part
# of the library's configuration, so v8-gn.h must not impose it.
	${SED} -e '/^#ifndef V8_DEPRECATION_WARNINGS$$/,/^#endif .*V8_DEPRECATION_WARNINGS$$/d' \
	    -e '/^#ifndef V8_IMMINENT_DEPRECATION_WARNINGS$$/,/^#endif .*V8_IMMINENT_DEPRECATION_WARNINGS$$/d' \
	    ${_V8_OUTDIR}/gen/include/v8-gn.h \
	    > ${STAGEDIR}${PREFIX}/include/${_GNDIR}/v8-gn.h
.  for pc in v8 v8_libbase v8_libplatform
	${INSTALL_DATA} ${WRKDIR}/${pc}.pc \
	    ${STAGEDIR}${PREFIX}/libdata/pkgconfig/${pc}${_SUFFIX}.pc
.  endfor
.endif

# The static roots exist only with pointer compression, i.e. in capped
.if ${_V8_FLAVOR} != capped
regenerate-static-roots:
	@cd ${MASTERDIR} && ${MAKE} FLAVOR=capped ${.TARGET}
.endif

.include <bsd.port.mk>
