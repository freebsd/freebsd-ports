PORTNAME=	opencode
DISTVERSIONPREFIX=	v
DISTVERSION=	2.6.6
CATEGORIES=	misc

# Upstream ships no FreeBSD builds of OpenTUI's Zig core, fff's Rust cdylib, the
# opencode-pty terminal daemon or the web UI, so the port builds them from
# source (extra source trees plus a Rune/WASM web UI bundle) and embeds
# everything into a single `bun --compile` executable.  See
# files/setup-*-freebsd.py, files/build-webui-freebsd.sh and files/*.patch.
#
# OPENTUI_VERSION and FFF_VERSION must match the pinned @opentui/core and
# @ff-labs/fff-bun releases (the root package.json catalog and
# packages/core/package.json) or the native FFI ABI breaks.
OPENTUI_VERSION=	0.9.18
FFF_VERSION=	0.10.5
#
# opencode-pty is the persistent terminal daemon the client spawns.  It is built
# from the same source tree as the client (packages/process-daemon), and
# GHOSTTY_REVISION must match its ghostty-revision file, or the client rejects
# the daemon as a protocol mismatch.
GHOSTTY_REVISION=	83fb95624b0439ee660c2679b43b38c8b63769cd

MASTER_SITES=	https://registry.npmjs.org/@ff-labs/fff-bun/-/:fffbun
DISTFILES=	fff-bun-${FFF_VERSION}.tgz:fffbun
DIST_SUBDIR=	${PORTNAME}

USES=		cpe python:build cargo gmake
CPE_VENDOR=	anoma
CPE_TARGET_SW=	-

# The port drives the whole build; keep cargo.mk from adding its own
# do-build/do-install/do-test.
CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no
USE_GITHUB=	yes
GH_ACCOUNT=	anomalyco
GH_PROJECT=	opencode
GH_TAGNAME=	v${DISTVERSION}
GH_TUPLE=	anomalyco:opentui:v${OPENTUI_VERSION}:opentui \
		dmtrKovalenko:fff:v${FFF_VERSION}:fff \
		ghostty-org:ghostty:${GHOSTTY_REVISION}:ghostty

MAINTAINER=	samm@FreeBSD.org
COMMENT=	AI coding agent for the terminal
WWW=		https://opencode.ai/ \
		https://github.com/anomalyco/opencode

LICENSE=	MIT

ONLY_FOR_ARCHS=		aarch64 amd64
ONLY_FOR_ARCHS_REASON=	OpenTUI's Zig core is only wired up for FreeBSD/aarch64 and FreeBSD/amd64

# node24/npm-node24: web UI build scripts and node-gyp (for @parcel/watcher).
BUILD_DEPENDS=	${LOCALBASE}/bin/bun:lang/bun \
		${LOCALBASE}/bin/zig:lang/zig \
		${LOCALBASE}/bin/node:www/node24 \
		npm-node24>0:www/npm-node24 \
		${LOCALBASE}/bin/brotli:archivers/brotli \
		${LOCALBASE}/bin/wasm-opt:devel/binaryen

# post-fetch warms the offline bun/Ghostty Zig caches and webui cargo vendor,
# so bun/zig/rust/ca_root_nss are needed.  Zig 0.16 hardcodes /etc/ssl/cert.pem
# on FreeBSD; ca_root_nss provides it.
FETCH_DEPENDS=	${LOCALBASE}/bin/bun:lang/bun \
		${LOCALBASE}/bin/zig:lang/zig \
		${LOCALBASE}/bin/cargo:lang/rust \
		${LOCALBASE}/share/certs/ca-root-nss.crt:security/ca_root_nss

# OpenCode's bundled ripgrep bootstrap has no FreeBSD build and only falls back
# to a system `rg`, so make sure one exists: it backs the non-VCS file search
# and the grep/glob tools.
RUN_DEPENDS=	rg:textproc/ripgrep

OPENTUI_WRKSRC=	${WRKDIR}/opentui-${OPENTUI_VERSION}
FFF_WRKSRC=	${WRKDIR}/fff-${FFF_VERSION}
OPENCODE_PTY_WRKSRC=	${WRKSRC}/packages/process-daemon
GHOSTTY_WRKSRC=		${WRKDIR}/ghostty-${GHOSTTY_REVISION}

# Build only the fff C-ABI cdylib (not the nvim/python/mcp crates).
CARGO_BUILD_ARGS=	--package fff-c
FFF_SO=			${CARGO_TARGET_DIR}/release/libfff_c.so

BUN=			${LOCALBASE}/bin/bun
ZIG=			${LOCALBASE}/bin/zig
NODE=			${LOCALBASE}/bin/node
NODE_GYP=		${LOCALBASE}/lib/node_modules/npm/node_modules/node-gyp/bin/node-gyp.js
BUN_INSTALL_CACHE_DIR=	${WRKDIR}/bun-cache
WEBUI_WASM_DIR=	${WRKDIR}/gen-webui
WEBUI_WASM_CACHE=	${DISTDIR}/${DIST_SUBDIR}/opencode-webui-wasm-${DISTVERSION}.tar.gz
BUN_CACHE_TARBALL=	${DISTDIR}/${DIST_SUBDIR}/opencode-bun-cache-${DISTVERSION}.tar.gz
ZIG_PTY_CACHE_DIR=	${WRKDIR}/zig-pty-cache
ZIG_PTY_CACHE=		${DISTDIR}/${DIST_SUBDIR}/opencode-pty-zig-cache-${DISTVERSION}.tar.gz
WEBUI_CARGO_VENDOR_DIR=	${WRKDIR}/cargo-vendor-web
WEBUI_CARGO_VENDOR=	${DISTDIR}/${DIST_SUBDIR}/opencode-webui-cargo-vendor-${DISTVERSION}.tar.gz
WEBUI_CARGO_CONFIG=	${WRKDIR}/.cargo-config-web-vendor.toml
WEBUI_SIDECARS=		${DISTDIR}/${DIST_SUBDIR}/opencode-webui-sidecars-${DISTVERSION}.tar.gz
WEBUI_SIDECARS_DIR=	${WRKDIR}/webui-sidecars

PLIST_FILES=	bin/${PORTNAME} \
		lib/opencode/watcher.node

.include <bsd.port.pre.mk>

# cargo.mk hard-assigns CARGO_WRKSRC from WRKSRC, so point it at the fff tree.
CARGO_WRKSRC=	${FFF_WRKSRC}

# OpenTUI/Bun arch names differ from ARCH: x64/arm64 for the JS side, and
# x86_64-freebsd/aarch64-freebsd for the Zig artifact directory.
.if ${ARCH} == amd64
OPENTUI_ARCH=	x64
OPENTUI_ZIGDIR=	x86_64-freebsd
.elif ${ARCH} == aarch64
OPENTUI_ARCH=	arm64
OPENTUI_ZIGDIR=	aarch64-freebsd
.endif

OPENTUI_SO=		${OPENTUI_WRKSRC}/packages/native/lib/${OPENTUI_ZIGDIR}/libopentui.so
OPENCODE_BIN=		${WRKSRC}/packages/cli/dist/cli-freebsd-${OPENTUI_ARCH}/bin/opencode
# Built from source by this port and embedded into the executable (see do-build).
OPENCODE_PTY_BIN=	${CARGO_TARGET_DIR}/release/opencode-pty

# Build the offline caches at fetch time.  The generated archives live in
# DISTDIR but are deliberately not listed in DISTFILES, so `make checksum` does
# not try to verify the generated files.
post-fetch:
	@${ECHO_MSG} "===> Warming bun install cache"
	@${RM} -rf ${WRKDIR}/gen && ${MKDIR} ${WRKDIR}/gen
	@${TAR} xf ${DISTDIR}/${DIST_SUBDIR}/${DISTFILE_DEFAULT} -C ${WRKDIR}/gen
	@for p in ${BUN_CACHE_TARBALL} /distfiles/${DIST_SUBDIR}/opencode-bun-cache-${DISTVERSION}.tar.gz /portdistfiles/${DIST_SUBDIR}/opencode-bun-cache-${DISTVERSION}.tar.gz; do \
		if [ -f "$$p" ] && [ ! -f ${BUN_CACHE_TARBALL} ]; then ${CP} "$$p" ${BUN_CACHE_TARBALL}; break; fi; \
	done
	@if [ ! -f ${BUN_CACHE_TARBALL} ]; then \
		cd ${WRKDIR}/gen/opencode-${DISTVERSION} && \
		${SETENV} BUN_INSTALL_CACHE_DIR=${BUN_INSTALL_CACHE_DIR} \
			${BUN} install --frozen-lockfile && \
		${TAR} czf ${BUN_CACHE_TARBALL} -C ${BUN_INSTALL_CACHE_DIR} . ; \
	fi
	@if [ ! -f ${WEBUI_WASM_CACHE} ]; then \
		${ECHO_MSG} "===> Staging Web UI WASM fallbacks"; \
		${RM} -rf ${WEBUI_WASM_DIR} && ${MKDIR} ${WEBUI_WASM_DIR} && \
		${CP} ${FILESDIR}/webui-wasm-package.json ${WEBUI_WASM_DIR}/package.json && \
		cd ${WEBUI_WASM_DIR} && \
		${SETENV} BUN_INSTALL_CACHE_DIR=${BUN_INSTALL_CACHE_DIR} ${BUN} install && \
		${TAR} czf ${WEBUI_WASM_CACHE} -C ${WEBUI_WASM_DIR} node_modules ; \
	fi
	@for p in ${ZIG_PTY_CACHE} /distfiles/${DIST_SUBDIR}/opencode-pty-zig-cache-${DISTVERSION}.tar.gz /portdistfiles/${DIST_SUBDIR}/opencode-pty-zig-cache-${DISTVERSION}.tar.gz; do \
		if [ -f "$$p" ] && [ ! -f ${ZIG_PTY_CACHE} ]; then ${CP} "$$p" ${ZIG_PTY_CACHE}; break; fi; \
	done
	@if [ ! -f ${ZIG_PTY_CACHE} ]; then \
		${ECHO_MSG} "===> Warming the Ghostty Zig dependency cache"; \
		${RM} -rf ${WRKDIR}/gen-ghostty && ${MKDIR} ${WRKDIR}/gen-ghostty && \
		${TAR} xf ${DISTDIR}/${DIST_SUBDIR}/${DISTFILE_ghostty} \
			-C ${WRKDIR}/gen-ghostty && \
		${MKDIR} ${ZIG_PTY_CACHE_DIR}/p && \
		(${CP} ${DISTDIR}/${DIST_SUBDIR}/zig-cache/p/* ${ZIG_PTY_CACHE_DIR}/p/ 2>/dev/null || ${CP} /distfiles/${DIST_SUBDIR}/zig-cache/p/* ${ZIG_PTY_CACHE_DIR}/p/ 2>/dev/null || ${CP} /portdistfiles/${DIST_SUBDIR}/zig-cache/p/* ${ZIG_PTY_CACHE_DIR}/p/ 2>/dev/null || true) && \
		cd ${WRKDIR}/gen-ghostty/ghostty-${GHOSTTY_REVISION} && \
		${SETENV} ZIG_GLOBAL_CACHE_DIR=${ZIG_PTY_CACHE_DIR} \
			${ZIG} build --fetch=all && \
		${TAR} czf ${ZIG_PTY_CACHE} -C ${ZIG_PTY_CACHE_DIR} . ; \
	fi
	@for p in ${WEBUI_CARGO_VENDOR} /distfiles/${DIST_SUBDIR}/opencode-webui-cargo-vendor-${DISTVERSION}.tar.gz /portdistfiles/${DIST_SUBDIR}/opencode-webui-cargo-vendor-${DISTVERSION}.tar.gz; do \
		if [ -f "$$p" ] && [ ! -f ${WEBUI_CARGO_VENDOR} ]; then ${CP} "$$p" ${WEBUI_CARGO_VENDOR}; break; fi; \
	done
	@if [ ! -f ${WEBUI_CARGO_VENDOR} ]; then \
		${ECHO_MSG} "===> Vendoring web UI cargo dependencies (offline cache)"; \
		${RM} -rf ${WEBUI_CARGO_VENDOR_DIR} ${WRKDIR}/.cargo-home-web && ${MKDIR} ${WEBUI_CARGO_VENDOR_DIR} ${WRKDIR}/.cargo-home-web; \
		cd ${WRKDIR}/gen/opencode-${DISTVERSION}/packages/desktop && \
		${SETENV} HOME=${WRKDIR} CARGO_HOME=${WRKDIR}/.cargo-home-web \
			${CARGO} vendor --manifest-path Cargo.toml ${WEBUI_CARGO_VENDOR_DIR} > ${WEBUI_CARGO_CONFIG} && \
		if [ -f ${WRKDIR}/gen/opencode-${DISTVERSION}/packages/desktop/tools/terminal-wasm/Cargo.toml ]; then \
			cd ${WRKDIR}/gen/opencode-${DISTVERSION}/packages/desktop && \
			${SETENV} HOME=${WRKDIR} CARGO_HOME=${WRKDIR}/.cargo-home-web \
				${CARGO} vendor --manifest-path tools/terminal-wasm/Cargo.toml --sync tools/terminal-wasm/Cargo.toml --sync Cargo.toml ${WEBUI_CARGO_VENDOR_DIR} > ${WEBUI_CARGO_CONFIG} ; \
		fi && \
		${TAR} czf ${WEBUI_CARGO_VENDOR} -C ${WRKDIR} cargo-vendor-web .cargo-config-web-vendor.toml ; \
	fi

post-extract:
	@${MKDIR} ${BUN_INSTALL_CACHE_DIR}
	@${TAR} xf ${BUN_CACHE_TARBALL} -C ${BUN_INSTALL_CACHE_DIR}
	@${MKDIR} ${ZIG_PTY_CACHE_DIR}
	@${TAR} xf ${ZIG_PTY_CACHE} -C ${ZIG_PTY_CACHE_DIR}
	@${TAR} xf ${WEBUI_CARGO_VENDOR} -C ${WRKDIR}
	@${SED} -i '' 's|directory = ".*cargo-vendor-web"|directory = "${WEBUI_CARGO_VENDOR_DIR}"|' ${WEBUI_CARGO_CONFIG}
	@for p in ${WEBUI_SIDECARS} /distfiles/${DIST_SUBDIR}/opencode-webui-sidecars-${DISTVERSION}.tar.gz /portdistfiles/${DIST_SUBDIR}/opencode-webui-sidecars-${DISTVERSION}.tar.gz; do \
		if [ -f "$$p" ] && [ ! -f ${WEBUI_SIDECARS} ]; then ${CP} "$$p" ${WEBUI_SIDECARS}; break; fi; \
	done
	@${MKDIR} ${WEBUI_SIDECARS_DIR}
	@${TAR} xf ${WEBUI_SIDECARS} -C ${WEBUI_SIDECARS_DIR}

# OpenTUI and Ghostty are extra source trees, and opencode-pty lives in
# packages/process-daemon, so their patches are applied by hand.
post-patch:
	@${PATCH} -d ${OPENTUI_WRKSRC} -p0 --batch < ${FILESDIR}/opentui-build.zig.patch
	@${PATCH} -d ${OPENTUI_WRKSRC} -p0 --batch < ${FILESDIR}/opentui-ghostty-vt-freebsd.patch
	@${PATCH} -d ${OPENCODE_PTY_WRKSRC} -p1 --batch < ${FILESDIR}/opencode-pty-build.rs.patch
	@${PATCH} -d ${OPENCODE_PTY_WRKSRC} -p1 --batch < ${FILESDIR}/opencode-pty-ghostty-1.4.patch

do-build:
	@${ECHO_MSG} "===> Installing OpenCode dependencies (offline)"
	@cd ${WRKSRC} && ${SETENV} BUN_INSTALL_CACHE_DIR=${BUN_INSTALL_CACHE_DIR} \
		${BUN} install --frozen-lockfile
	@${ECHO_MSG} "===> Building the @parcel/watcher kqueue backend"
	@for d in ${WRKSRC}/node_modules/.bun/@parcel+watcher@*/node_modules/@parcel/watcher; do \
		[ -d "$${d}" ] || continue; \
		(cd "$${d}" && ${SETENV} HOME=${WRKDIR} ${MAKE_ENV} \
			${NODE} ${NODE_GYP} rebuild --nodedir=${LOCALBASE} --python=${PYTHON_CMD}); \
	done
	@${ECHO_MSG} "===> Installing @ff-labs/fff-bun (upstream ships no FreeBSD package)"
	@${MKDIR} ${WRKSRC}/node_modules/@ff-labs
	@${RM} -rf ${WRKSRC}/node_modules/@ff-labs/fff-bun
	@${MKDIR} ${WRKSRC}/node_modules/@ff-labs/fff-bun
	@${TAR} xf ${DISTDIR}/${DIST_SUBDIR}/fff-bun-${FFF_VERSION}.tgz \
		-C ${WRKSRC}/node_modules/@ff-labs/fff-bun --strip-components=1
	@${ECHO_MSG} "===> Adding Web UI WASM fallbacks"
	@${TAR} xf ${WEBUI_WASM_CACHE} -C ${WRKSRC}
	@${MKDIR} ${WRKSRC}/node_modules/lightningcss-freebsd-arm64
	@${ECHO_CMD} '{"name":"lightningcss-freebsd-arm64","version":"1.32.0","main":"index.js"}' \
		> ${WRKSRC}/node_modules/lightningcss-freebsd-arm64/package.json
	@${ECHO_CMD} 'module.exports = require("lightningcss-wasm")' \
		> ${WRKSRC}/node_modules/lightningcss-freebsd-arm64/index.js
	@${ECHO_MSG} "===> Building OpenTUI native core"
	@cd ${OPENTUI_WRKSRC}/packages/native && \
		${SETENV} HOME=${WRKDIR} \
			ZIG_GLOBAL_CACHE_DIR=${WRKDIR}/zig-cache \
			ZIG_LOCAL_CACHE_DIR=${WRKDIR}/zig-cache-local \
			${SH} scripts/prepare-zig-deps.sh && \
		${SETENV} HOME=${WRKDIR} \
			ZIG_GLOBAL_CACHE_DIR=${WRKDIR}/zig-cache \
			ZIG_LOCAL_CACHE_DIR=${WRKDIR}/zig-cache-local \
			${ZIG} build -Doptimize=ReleaseFast
	@${ECHO_MSG} "===> Wiring OpenTUI for FreeBSD"
	@cd ${WRKSRC} && ${PYTHON_CMD} ${FILESDIR}/setup-opentui-freebsd.py \
		"${WRKSRC}" "${OPENTUI_SO}" "${OPENTUI_VERSION}" "${OPENTUI_ARCH}"
	@${ECHO_MSG} "===> Building the fff native library"
	@${CARGO_CARGO_RUN} build --manifest-path ${CARGO_CARGOTOML} ${CARGO_BUILD_ARGS}
	@${ECHO_MSG} "===> Wiring fff for FreeBSD"
	@cd ${WRKSRC} && ${PYTHON_CMD} ${FILESDIR}/setup-fff-freebsd.py \
		"${WRKSRC}" "${FFF_SO}" "${FFF_VERSION}" "${OPENTUI_ARCH}"
	@${ECHO_MSG} "===> Building the opencode-pty terminal daemon"
	@cd ${OPENCODE_PTY_WRKSRC} && ${SETENV} ${CARGO_ENV} \
		HOME=${WRKDIR} \
		ZIG_GLOBAL_CACHE_DIR=${ZIG_PTY_CACHE_DIR} \
		GHOSTTY_SOURCE_DIR=${GHOSTTY_WRKSRC} \
		OPENCODE_ZIG_CPU=baseline \
		${CARGO} build --release --locked
	@test -x ${OPENCODE_PTY_BIN} || (${ECHO_MSG} "Missing ${OPENCODE_PTY_BIN}"; ${FALSE})
	@${ECHO_MSG} "===> Building the web UI (Rune/WASM, offline)"
	@cd ${WRKSRC} && ${SETENV} \
		HOME=${WRKDIR} \
		WRKDIR=${WRKDIR} \
		WRKSRC=${WRKSRC} \
		ZIG=${ZIG} \
		NODE=${NODE} \
		BROTLI=${LOCALBASE}/bin/brotli \
		WASM_OPT=${LOCALBASE}/bin/wasm-opt \
		PYTHON=${PYTHON_CMD} \
		CARGO=${CARGO} \
		OFFLINE=1 \
		VENDOR_DIR=${WEBUI_CARGO_VENDOR_DIR} \
		CARGO_CONFIG_VENDOR=${WEBUI_CARGO_CONFIG} \
		WEBUI_SIDECARS_DIR=${WEBUI_SIDECARS_DIR} \
		${SH} ${FILESDIR}/build-webui-freebsd.sh
	@${ECHO_MSG} "===> Compiling the OpenCode binary (with embedded web UI)"
	@cd ${WRKSRC}/packages/cli && ${SETENV} \
		HOME=${WRKDIR} \
		OPENCODE_VERSION=${DISTVERSION} \
		OPENCODE_TARGET=freebsd-${OPENTUI_ARCH} \
		BUN_INSTALL_CACHE_DIR=${BUN_INSTALL_CACHE_DIR} \
		OPENCODE_PTY_BIN=${OPENCODE_PTY_BIN} \
		OPENCODE_WEB_DIR=${WRKSRC}/packages/desktop/target/web \
		${BUN} run script/build.ts \
			--skip-install \
			--skip-web-ui \
			--outdir=dist
	@test -x ${OPENCODE_BIN} || (${ECHO_MSG} "Missing ${OPENCODE_BIN}"; ${FALSE})

do-install:
	# bun --compile appends the standalone payload to the executable.  Stripping
	# it (the default ${INSTALL_PROGRAM}) discards that payload, leaving a binary
	# that runs as plain bun, so install it unstripped.
	${INSTALL} -m 555 ${OPENCODE_BIN} ${STAGEDIR}${PREFIX}/bin/opencode
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/opencode
	@for f in ${WRKSRC}/node_modules/.bun/@parcel+watcher@*/node_modules/@parcel/watcher/build/Release/watcher.node; do \
		[ -f "$${f}" ] || continue; \
		${INSTALL} -m 555 "$${f}" ${STAGEDIR}${PREFIX}/lib/opencode/watcher.node; \
	done

do-test:
	@${ECHO_MSG} "==> Running OpenCode smoke test..."
	${STAGEDIR}${PREFIX}/bin/opencode --version
	@${ECHO_MSG} "==> Checking the fff native library is embedded..."
	@if ! ${GREP} -aq "crates/fff-c/src" ${STAGEDIR}${PREFIX}/bin/opencode; then \
		${ECHO_MSG} "ERROR: the fff native library is not embedded in the binary"; \
		${FALSE}; \
	fi
	@${ECHO_MSG} "==> Checking the opencode-pty terminal daemon is embedded..."
	@if ! ${GREP} -aq "libghostty" ${STAGEDIR}${PREFIX}/bin/opencode; then \
		${ECHO_MSG} "ERROR: the opencode-pty terminal daemon is not embedded in the binary"; \
		${FALSE}; \
	fi
	@${ECHO_MSG} "==> Checking the @parcel/watcher native binding is installed..."
	@test -f ${STAGEDIR}${PREFIX}/lib/opencode/watcher.node || \
		(${ECHO_MSG} "ERROR: watcher.node is missing"; ${FALSE})

.include <bsd.port.post.mk>
