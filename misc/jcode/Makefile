PORTNAME=	jcode
DISTVERSIONPREFIX=	v
DISTVERSION=	1.12.0
CATEGORIES=	misc devel

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Terminal coding agent that runs many sessions from one daemon
WWW=		https://github.com/1jehuang/jcode

LICENSE=	FORMLANG MIT
LICENSE_COMB=	multi
LICENSE_NAME_FORMLANG=	FormLang Community License 1.0
LICENSE_FILE_FORMLANG=	${WRKSRC}/docs/FORM_MERMAID_LICENSE.md
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE
LICENSE_PERMS_FORMLANG=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	upstream supports 64-bit x86 and ARM only

LIB_DEPENDS=	libonig.so:devel/oniguruma \
		libzstd.so:archivers/zstd
RUN_DEPENDS=	bash:shells/bash \
		git:devel/git

USES=		cargo llvm:build pkgconfig sqlite ssl
USE_GITHUB=	yes
GH_ACCOUNT=	1jehuang

CARGO_BUILD_ARGS=	--package ${PORTNAME} --bin ${PORTNAME}
CARGO_ENV=	CARGO_BUILD_RUSTC_WRAPPER= \
		CARGO_INCREMENTAL=0 \
		CARGO_PROFILE_RELEASE_OPT_LEVEL=3 \
		JCODE_BUILD_CHANGELOG_RAW= \
		JCODE_BUILD_GIT_DATE=unknown \
		JCODE_BUILD_GIT_DIRTY=false \
		JCODE_BUILD_GIT_HASH=ports \
		JCODE_BUILD_GIT_ON_MAIN=true \
		JCODE_BUILD_GIT_TAG=${DISTVERSIONFULL} \
		JCODE_BUILD_SEMVER=${DISTVERSIONFULL} \
		JCODE_RELEASE_BUILD=1 \
		LIBCLANG_PATH=${LLVM_PREFIX}/lib \
		LIBSQLITE3_SYS_USE_PKG_CONFIG=1 \
		RUSTONIG_SYSTEM_LIBONIG=1 \
		ZSTD_SYS_USE_PKG_CONFIG=1
CARGO_INSTALL=	no

PLIST_FILES=	bin/${PORTNAME}

post-patch:
	@${REINPLACE_CMD} -e 's|%%PKGBASE%%|${PKGBASE}|' \
		${WRKSRC}/crates/jcode-app-core/src/update.rs \
		${WRKSRC}/crates/jcode-app-core/src/update_preview.rs
	@${REINPLACE_CMD} -e 's|%%PREFIX%%|${PREFIX}|' \
		${WRKSRC}/crates/jcode-build-support/src/paths.rs

do-install:
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/*/${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
