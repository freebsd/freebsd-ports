PORTNAME=	open-interpreter
DISTVERSIONPREFIX=	rust-v
DISTVERSION=	0.0.71
PORTREVISION=	1
CATEGORIES=	misc devel

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Coding agent tuned for low-cost and open models
WWW=		https://www.openinterpreter.com/ \
		https://github.com/openinterpreter/openinterpreter

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64 powerpc64 powerpc64le

BUILD_DEPENDS=	gn:devel/gn \
		protoc:devel/protobuf \
		${LOCALBASE}/libdata/pkgconfig/glib-2.0.pc:devel/glib20
LIB_DEPENDS=	libzstd.so:archivers/zstd \
		libdbus-1.so:devel/dbus \
		libonig.so:devel/oniguruma
RUN_DEPENDS=	bash:shells/bash \
		rg:textproc/ripgrep

USES=		cargo dos2unix llvm:min=21 ninja:build python:build \
		shebangfix ssl

DOS2UNIX_WRKSRC=${WRKSRC_crate_mxc_telemetry}
DOS2UNIX_REGEX=	.*/Cargo\.toml

USE_GITHUB=	yes
GH_ACCOUNT=	openinterpreter
GH_PROJECT=	openinterpreter

SHEBANG_FILES=	codex-rs/skills/src/assets/samples/*/scripts/*.py

LTO_UNSAFE=	yes

CARGO_CARGOTOML=	${BUILD_WRKSRC}/Cargo.toml
CARGO_CARGOLOCK=	${BUILD_WRKSRC}/Cargo.lock
CARGO_BUILD_ARGS=	--bin codex \
			--bin codex-code-mode-host
CARGO_ENV=		CARGO_PROFILE_RELEASE_LTO=false \
			OPENSSL_NO_VENDOR=1 \
			V8_FROM_SOURCE=1 \
			GN=${LOCALBASE}/bin/gn \
			NINJA=${NINJA_CMD} \
			CLANG_BASE_PATH=${LLVM_PREFIX}

BINARY_ALIAS=	python3=${PYTHON_CMD} \
		cpp=${LOCALBASE}/bin/clang-cpp${LLVM_VERSION} \
		cc=${LOCALBASE}/bin/clang${LLVM_VERSION} \
		c++=${LOCALBASE}/bin/clang++${LLVM_VERSION} \
		ar=${LOCALBASE}/bin/llvm-ar${LLVM_VERSION} \
		nm=${LOCALBASE}/bin/llvm-nm${LLVM_VERSION} \
		ld=${LOCALBASE}/bin/ld.lld${LLVM_VERSION}
PORTSCOUT=	limit:^rust-v[0-9]\.

BUILD_WRKSRC=	${WRKSRC}/codex-rs

APPDIR=		${PREFIX}/libexec/${PORTNAME}

PLIST_FILES=	bin/interpreter \
		libexec/${PORTNAME}/codex-code-mode-host \
		libexec/${PORTNAME}/interpreter
PORTDOCS=	README.md config.md

OPTIONS_DEFINE=		COMPLETIONS DOCS
OPTIONS_DEFAULT=	COMPLETIONS

COMPLETIONS_DESC=	Build and/or install shell completions

COMPLETIONS_PLIST_FILES=etc/bash_completion.d/interpreter \
			share/fish/completions/interpreter.fish \
			share/zsh/site-functions/_interpreter

.include <bsd.port.options.mk>

.if ${ARCH} == powerpc64
PATCH_DEPENDS=	${LOCALBASE}/sbin/icupkg:devel/icu
ICUDATA_MAJOR=	${WRKSRC_crate_deno_core_icudata:T:R:E}
.endif

post-extract:
	@${MKDIR} ${WRKSRC_crate_v8}/third_party/icu/common
	@${CP} ${WRKSRC_crate_deno_core_icudata}/src/icudtl.dat \
		${WRKSRC_crate_v8}/third_party/icu/common

post-patch:
	@${BSDMAKE} PATCHDIR=${PATCHDIR}/v8 \
		WRKSRC=${WRKSRC_crate_v8} do-patch
	@${REINPLACE_CMD} -e 's|/bin/bash|${LOCALBASE}&|' \
		${BUILD_WRKSRC}/cli/src/debug_sandbox/pid_tracker.rs \
		${BUILD_WRKSRC}/core/src/command_canonicalization.rs \
		${BUILD_WRKSRC}/core/src/exec_policy.rs \
		${BUILD_WRKSRC}/core/src/harness/kimi_cli.rs \
		${BUILD_WRKSRC}/core/src/harness/kimi_code.rs \
		${BUILD_WRKSRC}/core/src/tools/runtimes/mod.rs \
		${BUILD_WRKSRC}/shell-command/src/parse_command.rs \
		${BUILD_WRKSRC}/shell-command/src/shell_detect.rs \
		${BUILD_WRKSRC}/tui/src/exec_command.rs
	@${REINPLACE_CMD} -e 's|python3|${PYTHON_VERSION}|' \
		${BUILD_WRKSRC}/config/src/config_requirements.rs \
		${BUILD_WRKSRC}/core-plugins/src/script_attribution.rs \
		${BUILD_WRKSRC}/core/src/exec_policy.rs \
		${BUILD_WRKSRC}/hooks/src/events/compact.rs \
		${BUILD_WRKSRC}/hooks/src/events/post_tool_use.rs \
		${BUILD_WRKSRC}/skills/src/invocation.rs \
		${BUILD_WRKSRC}/tui/src/debug_config.rs \
		${BUILD_WRKSRC}/tui/src/exec_command.rs \
		${BUILD_WRKSRC}/tui/src/render/highlight.rs
.if ${ARCH} == powerpc64
# ICU refuses data that is not in the host byte order
	@${CP} ${WRKSRC_crate_deno_core_icudata}/src/icudtl.dat \
		${WRKDIR}/icudt${ICUDATA_MAJOR}l.dat
	@${LOCALBASE}/sbin/icupkg -tb --ignore-deps \
		${WRKDIR}/icudt${ICUDATA_MAJOR}l.dat ${WRKDIR}/icudt${ICUDATA_MAJOR}b.dat
	@${CP} ${WRKDIR}/icudt${ICUDATA_MAJOR}b.dat \
		${WRKSRC_crate_deno_core_icudata}/src/icudtl.dat
.endif

post-build-COMPLETIONS-on:
	@${MKDIR} ${WRKSRC}/completions
.for sh in bash fish zsh
	${SETENV} OPEN_INTERPRETER_BRAND=1 ${CARGO_TARGET_DIR}/*/codex \
		completion ${sh} > ${WRKSRC}/completions/interpreter.${sh}
.endfor

do-install:
	@${MKDIR} ${STAGEDIR}${APPDIR}
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/*/codex \
		${STAGEDIR}${APPDIR}/interpreter
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/*/codex-code-mode-host \
		${STAGEDIR}${APPDIR}
	${RLN} ${STAGEDIR}${APPDIR}/interpreter ${STAGEDIR}${PREFIX}/bin

do-install-COMPLETIONS-on:
	@${MKDIR} ${COMPLETIONS_PLIST_FILES:H:S|^|${STAGEDIR}${PREFIX}/|}
.for sh in bash fish zsh
	${INSTALL_DATA} ${WRKSRC}/completions/interpreter.${sh} \
		${COMPLETIONS_PLIST_FILES:M*${sh}*:S|^|${STAGEDIR}${PREFIX}/|}
.endfor

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${PORTDOCS:S|^|${BUILD_WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
