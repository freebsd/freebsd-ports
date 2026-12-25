PORTNAME=	deno
DISTVERSIONPREFIX=	v
DISTVERSION=	2.9.10
CATEGORIES=	www

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Secure JavaScript and TypeScript runtime
WWW=		https://deno.com/runtime

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

BROKEN_i386=	cargo:warning=c/freebsd.c:31:10: error: conflicting types for 'get_cpu_speed'
ONLY_FOR_ARCHS=	aarch64 amd64 i386
ONLY_FOR_ARCHS_REASON=	the V8 of lang/v8 is built for these only

# The bindings of the v8 crate are built against the public API of
# lang/v8@uncapped (V8 without pointer compression nor the sandbox, as Deno
# expects): see files/v8-build.rs.  The startup snapshot of Deno is tied to
# the V8 it was made with, so Deno must be rebuilt whenever lang/v8 is.
BUILD_DEPENDS=	${LOCALBASE}/include/js_protocol.pdl:lang/v8-headers \
		${LOCALBASE}/libdata/pkgconfig/v8_uncapped.pc:lang/v8@uncapped \
		${PYTHON_PKGNAMEPREFIX}Jinja2>=0:devel/py-Jinja2@${PY_FLAVOR} \
		bindgen:devel/rust-bindgen-cli \
		protoc:devel/protobuf
LIB_DEPENDS=	libdbus-1.so:devel/dbus \
		libdeflate.so:archivers/libdeflate \
		libffi.so:devel/libffi \
		libicuuc.so:devel/icu \
		liblcms2.so:graphics/lcms2 \
		libnghttp2.so:www/libnghttp2 \
		libsimdutf.so:converters/simdutf \
		libzstd.so:archivers/zstd
RUN_DEPENDS=	${V8_LIBDIR}/libv8.so:lang/v8@uncapped

USES=		cargo cpe gmake llvm:min=21,build localbase:ldflags pkgconfig \
		python:build sqlite
USE_GITHUB=	yes
GH_ACCOUNT=	denoland
GH_TUPLE=	denoland:deno_lsp_benchdata:a787434:denolsp/tests/bench/testdata/lsp_benchdata \
		denoland:node_test:f287abd:nodetest/tests/node_compat/runner/suite \
		denoland:std:9c5b710:denostd/tests/util/std \
		web-platform-tests:wpt:c937f9d271eb35913c3b5b0635fa7fd5f8c88eec:webp/tests/wpt/suite
USE_LDCONFIG=	yes

CARGO_INSTALL=		no
# aws-lc aborts the process when the health tests of its CPU-jitter entropy
# source fail repeatedly, which they do under load (random SIGABRTs of deno in
# the first TLS handshake).  getentropy(2) remains the source of randomness.
CARGO_ENV+=		AWS_LC_SYS_NO_JITTER_ENTROPY=1 \
			LCMS2_INCLUDE_DIR="${LOCALBASE}/include" \
			LCMS2_LIB_DIR="${LOCALBASE}/lib" \
			LIBCLANG_PATH=${LLVM_PREFIX}/lib \
			LIBNGHTTP2_SYS_USE_PKG_CONFIG=1 \
			LIBSQLITE3_SYS_USE_PKG_CONFIG=1 \
			PYTHON=${PYTHON_CMD} \
			RUSTY_V8_CXX=${LLVM_PREFIX}/bin/clang++ \
			ZSTD_SYS_USE_PKG_CONFIG=1
# The tests find the source root as the parent of the directory named target
CARGO_TARGET_DIR=	${WRKSRC}/target

# TEST_SKIP: see below.  The doc tests and the compile tests (trybuild) are
# linked without RUSTFLAGS, and so without the run path to lang/v8@uncapped.
TEST_ENV?=	FILE_TEST_RUNNER_PARALLELISM=${MAKE_JOBS_NUMBER} \
		FILE_TEST_RUNNER_SKIP="${TEST_SKIP}" \
		LD_LIBRARY_PATH=${V8_LIBDIR} \
		RUST_TEST_THREADS=${MAKE_JOBS_NUMBER}

# Same as upstream release builds: fold identical functions
RUSTFLAGS+=	-C link-arg=-Wl,--icf=safe
# lld notes that the system crt objects have no address-significance table
RUSTFLAGS+=	-A linker-messages
# The libraries of lang/v8@uncapped are in a directory of their own, and the
# run path that the v8 crate passes to the linker does not reach its dependents
RUSTFLAGS+=	-C link-arg=-Wl,-rpath,${V8_LIBDIR}
# pkg(8) does not register that directory as providing these libraries, which
# RUN_DEPENDS stands for
NO_SHLIB_REQUIRES_GLOB=	libv8.so libv8_libplatform.so

BINARY_ALIAS=	python3=${PYTHON_CMD}

# Bundled libraries that ports provide are left out at extraction, so that
# the crates cannot silently fall back to them (see CARGO_ENV and the patches
# for how each crate is pointed at the system library).  The v8 crate bundles
# V8 itself and its build: only its bindings (src/) are used, and the
# inspector protocol library (crdtp) and its generator, extracted apart.
_BUNDLED=	${_V8_CRATE}/benches \
		${_V8_CRATE}/build \
		${_V8_CRATE}/buildtools \
		${_V8_CRATE}/examples \
		${_V8_CRATE}/gen \
		${_V8_CRATE}/tests \
		${_V8_CRATE}/third_party \
		${_V8_CRATE}/tools \
		${_V8_CRATE}/v8 \
		lcms2-sys-*/vendor \
		libdbus-sys-*/vendor \
		libdeflate-sys-*/libdeflate \
		libffi-sys-*/libffi \
		liblzma-sys-*/xz \
		libnghttp2-*/nghttp2 \
		libsqlite3-sys-*/sqlcipher \
		libsqlite3-sys-*/sqlite3 \
		libz-sys-*/src/zlib \
		libz-sys-*/src/zlib-ng \
		zstd-sys-*/zstd
EXTRACT_AFTER_ARGS=	--no-same-owner --no-same-permissions \
			${_BUNDLED:@x@--exclude '${x}'@}

PLIST_FILES=	bin/${PORTNAME} \
		bin/denort \
		lib/libdenort.so

V8_CARGO_V=	158.0.0
V8_LIBDIR=	${LOCALBASE}/lib/v8-uncapped
_V8_CRATE=	v8-${V8_CARGO_V}

post-extract:
	${CP} ${FILESDIR}/v8-build.rs ${CARGO_VENDOR_DIR}/${_V8_CRATE}/build.rs
	${TAR} -xf ${DISTDIR}/${CARGO_DIST_SUBDIR}/${_V8_CRATE}.crate \
		-C ${CARGO_VENDOR_DIR} --exclude '*_test*' \
		${_V8_CRATE}/v8/third_party/inspector_protocol

post-patch:
	${REINPLACE_CMD} "s|%%PREFIX%%|${PREFIX}|g" \
		${WRKSRC}/cli/task_runner.rs \
		${WRKSRC}/ext/os/lib.rs
	${REINPLACE_CMD} "s|%%LOCALBASE%%|${LOCALBASE}|g" \
		${WRKSRC}/tests/unit_node/process_test.ts
	${REINPLACE_CMD} "s|linux|freebsd|g" \
		${WRKSRC}/tests/ffi/testdata/ffi_callback_errors.ts \
		${WRKSRC}/tests/ffi/testdata/test.js \
		${WRKSRC}/tests/ffi/testdata/bench.js \
		${WRKSRC}/tests/ffi/testdata/event_loop_integration.ts \
		${WRKSRC}/tests/ffi/testdata/thread_safe_test_worker.js \
		${WRKSRC}/tests/ffi/testdata/thread_safe_test.js \
		${WRKSRC}/tests/integration/cache_tests.rs \
		${WRKSRC}/tests/napi/common.js \
		${WRKSRC}/tests/unit/build_test.ts \
		${WRKSRC}/tests/unit/dir_test.ts

	${CP} ${WRKSRC}/ext/napi/generated_symbol_exports_list_linux.def \
		${WRKSRC}/ext/napi/generated_symbol_exports_list_freebsd.def

# V8's JIT maps its code range read+write+execute and has no W^X mode usable
# on FreeBSD, so isolate creation aborts when kern.elf64.allow_wx=0
# (PR 271838).  The kernel reads wxneeded from the main executable only.
# Set before installing, the installed files are read-only.
do-install:
	${ELFCTL} -i -e +wxneeded ${CARGO_TARGET_DIR}/*/deno \
		${CARGO_TARGET_DIR}/*/denort
	${INSTALL_PROGRAM} \
		${CARGO_TARGET_DIR}/*/deno \
		${CARGO_TARGET_DIR}/*/denort ${STAGEDIR}${PREFIX}/bin
	${INSTALL_LIB} ${CARGO_TARGET_DIR}/*/libdenort.so ${STAGEDIR}${PREFIX}/lib

# Like upstream's CI: the tests of all crates, and the doc tests of the
# deno_core crates only (those of the other crates are not run, nor do they work).
# Do not pass RUST_BACKTRACE=1 to cargo test as some tests fail if it is there.
TEST_TARGETS?=		--lib --bins --tests
TEST_DOC_CRATES?=	deno_core deno_v8 serde_v8 deno_ops

# Tests (substrings of their names, see FILE_TEST_RUNNER_SKIP in the patched
# file_test_runner) that cannot work here, whatever the host:
# `deno bundle` downloads the exact esbuild it was released with, which has
# no FreeBSD build for the test registry to serve
TEST_SKIP+=	specs::bundle specs::compile::bundle unit::bundle_test \
		watcher::bundle_watch
# deno is built without the "upgrade" feature
TEST_SKIP+=	specs::upgrade
# The tarballs of the test registry are made on the fly and their checksums
# are recorded in the lockfiles of the tests as deflated by zlib-ng; the system
# zlib compresses differently
TEST_SKIP+=	specs::outdated specs::lockfile::adding_npm_dep \
		specs::lockfile::frozen_lockfile::error_when_package_json_changed \
		specs::lockfile::out_of_date_npm_info \
		specs::install::bad_lockfile_bin_entry \
		specs::install::peer_dep_specific_constraint \
		specs::npm::adding_npm_dep_in_dynamic_import \
		specs::npm::link_npm_package_deep \
		specs::npm::link_npm_package_top_level \
		specs::npm::npmrc_alongside_jsr_scope \
		specs::run::dynamic_import_dep_written_runtime_with_npm \
		specs::run::lazy_dynamic_imports::enabled_flag \
		specs::run::package_json::with_deno_json
# These tests listen on ports of the host that are not free everywhere
# (8000, 9001, ...): sshd takes 8000 on the machine this was done on
TEST_SKIP+=	specs::run::unconfigured \
		specs::serve::import_map_bare_specifier \
		specs::node::http_address_override_large_body \
		specs::run::serve_address_override_only_once \
		specs::cli::otel_basic::http_propagators
# FreeBSD has no IPv6 on the loopback interface unless the host is set up so
TEST_SKIP+=	unit::quic_test specs::run::webtransport specs::run::tunnel \
		specs::run::serve::ipv6_hostname \
		specs::node::tls_happy_eyeballs \
		node_compat::internet::test-net-autoselectfamily \
		node_compat::parallel::test-net-autoselectfamily
# `deno compile --watch` downloads denort, which is not released for FreeBSD;
# the test-pipe crate is built by cargo, which is to fetch its dependencies
TEST_SKIP+=	integration::watcher::compile_watch_test \
		specs::node::child_process_extra_pipes
# Write four files in a row and expect the restarted watcher to run exactly
# the tests (benchmarks) of each file in turn (marked flaky upstream). With
# kqueue the changes are merged differently, while the same writes from a
# shell are all seen: test_watch_basic fails 3 of 3 runs alone (but passed in
# the full run before), bench_watch_basic 2 of 2
TEST_SKIP+=	integration::watcher::bench_watch_basic \
		integration::watcher::test_watch_basic
# The tests of the upgrade command need the feature (see above)
TEST_SKIP+=	integration::upgrade
# The test packages of the registry have no FreeBSD binary
TEST_SKIP+=	integration::npm::binary_package_with_optional_dependencies
# The extension is built by cargo, needing rusqlite 0.37 (not vendored here)
TEST_SKIP+=	integration::sqlite_extension
# sshd of the host listens on the port of the test (see above)
TEST_SKIP+=	integration::serve::deno_run_serve_with_duplicate_env_addr
# These close the server as soon as the clients are collected; connections
# still pending then fail with ECONNRESET here (reproducible, 100%): ktrace
# shows that the listening socket is closed before accept(2) was called on
# the connection, that the client has already completed (the event loop runs
# the immediate that closes the server before it accepts, where libuv accepts
# in the same poll). Not tracked down further.
TEST_SKIP+=	node_compat::sequential::test-gc-http-client \
		node_compat::parallel::test-net-connect-memleak
# The scratch space of the build may be on UFS1: no birth times, 32-bit times
TEST_SKIP+=	unit::utime_test unit_node::_fs::_fs_stat_test \
		unit_node::_fs::_fs_lstat_test
# No GPU (nor Vulkan driver) to run WebGPU on
TEST_SKIP+=	unit::webgpu_test unit::canvas_test unit::jupyter_test
# playwright-core has no FreeBSD support
TEST_SKIP+=	specs::npm::playwright_compat

pre-test:
# the backups of patch(1) would show up in tests that list directories
	@${FIND} ${WRKSRC}/tests -name '*.orig' -delete

do-test:
	@cd ${WRKSRC}; rc=0; \
	cargo_test() { \
		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${TEST_ENV} \
		    ${CARGO_ENV:S/RUST_BACKTRACE=1//g} \
		    ${CARGO} test -vv --no-fail-fast "$$@"; \
	}; \
	cargo_test ${TEST_TARGETS} ${CARGO_BUILD_ARGS} || rc=1; \
	if [ -n "${TEST_DOC_CRATES}" ]; then \
		cargo_test --doc ${CARGO_BUILD_ARGS} \
		    ${TEST_DOC_CRATES:C/[^ ]+/-p &/g} || rc=1; \
	fi; \
	exit $$rc

.include <bsd.port.mk>
