PORTNAME=	goose
DISTVERSIONPREFIX=	v
DISTVERSION=	1.64.0
CATEGORIES=	misc devel
PKGNAMESUFFIX=	-cli

PATCH_SITES=	https://github.com/dialai-ca/llama-cpp-rs/commit/
PATCHFILES=	87cedfcb92d1e94d1ac0662ca6b49a8ad9f95e42.patch?full_index=1:-p2 \
		693b70882ec7da559fa7425cc599d366114b7cfa.patch?full_index=1:-p2

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Open source, extensible AI agent
WWW=		https://goose-docs.ai/ \
		https://github.com/aaif-goose/goose

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	cmake:devel/cmake-core
LIB_DEPENDS=	libdbus-1.so:devel/dbus \
		libonig.so:devel/oniguruma \
		libzstd.so:archivers/zstd
RUN_DEPENDS=	rg:textproc/ripgrep

USES=		cargo cpe llvm:build pkgconfig
CPE_VENDOR=	aaif-goose

USE_GITHUB=	yes
GH_ACCOUNT=	aaif-goose

PATCH_DIST_ARGS=	-d ${WRKSRC}/cargo-crates/llama-cpp-sys-2-0.1.146

CARGO_BUILD_ARGS=	--package goose-cli --bin ${PORTNAME}
CARGO_FEATURES=	--no-default-features \
		acp-http \
		aws-providers \
		bundled-mcp \
		chat-recall \
		code-mode \
		disable-update \
		live-voice \
		local-inference \
		online-model-meta \
		otel \
		platform-apps \
		rustls-tls \
		scheduler \
		system-keyring \
		telemetry \
		tree-sitter
CARGO_INSTALL=	no
CARGO_ENV=	LIBCLANG_PATH=${LLVM_PREFIX}/lib \
		RUSTONIG_SYSTEM_LIBONIG=1 \
		ZSTD_SYS_USE_PKG_CONFIG=1

CONFLICTS_INSTALL=	goose-db-migration-tool

PLIST_FILES=	bin/${PORTNAME} \
		etc/bash_completion.d/${PORTNAME} \
		share/fish/completions/${PORTNAME}.fish \
		share/zsh/site-functions/_${PORTNAME}

post-patch:
	@${REINPLACE_CMD} -e 's|"/bin/bash"|"${LOCALBASE}/bin/bash"|' \
		${WRKSRC}/crates/goose-mcp/src/subprocess.rs

post-build:
	@${MKDIR} ${WRKDIR}/completions
.for sh in bash fish zsh
	${CARGO_TARGET_DIR}/*/${PORTNAME} completion ${sh} > \
		${WRKDIR}/completions/${PORTNAME}.${sh}
.endfor

do-install:
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/*/${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/bash_completion.d \
		${STAGEDIR}${PREFIX}/share/fish/completions \
		${STAGEDIR}${PREFIX}/share/zsh/site-functions
	${INSTALL_DATA} ${WRKDIR}/completions/${PORTNAME}.bash \
		${STAGEDIR}${PREFIX}/etc/bash_completion.d/${PORTNAME}
	${INSTALL_DATA} ${WRKDIR}/completions/${PORTNAME}.fish \
		${STAGEDIR}${PREFIX}/share/fish/completions/${PORTNAME}.fish
	${INSTALL_DATA} ${WRKDIR}/completions/${PORTNAME}.zsh \
		${STAGEDIR}${PREFIX}/share/zsh/site-functions/_${PORTNAME}

.include <bsd.port.mk>
