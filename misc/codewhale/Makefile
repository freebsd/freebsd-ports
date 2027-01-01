PORTNAME=	codewhale
DISTVERSIONPREFIX=	v
DISTVERSION=	0.10.6
CATEGORIES=	misc devel

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Terminal coding agent for open-source and open-weight models
WWW=		https://codewhale.net/ \
		https://github.com/codewhale-hq/Codewhale

LICENSE=	APACHE20 MIT
LICENSE_COMB=	multi
LICENSE_FILE_APACHE20=	${WRKSRC}/crates/app-server-protocol/LICENSE-APACHE
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	upstream supports 64-bit x86 and ARM only

LIB_DEPENDS=	libonig.so:devel/oniguruma
RUN_DEPENDS=	git:devel/git

USES=		cargo llvm:build pkgconfig sqlite
USE_GITHUB=	yes
GH_ACCOUNT=	codewhale-hq
GH_PROJECT=	Codewhale

CARGO_BUILD_ARGS=	--package codewhale-cli --bin ${PORTNAME}
CARGO_ENV=	LIBCLANG_PATH=${LLVM_PREFIX}/lib \
		LIBSQLITE3_SYS_USE_PKG_CONFIG=1 \
		RUSTONIG_SYSTEM_LIBONIG=1
CARGO_INSTALL=	no

PLIST_FILES=	bin/codew \
		bin/${PORTNAME} \
		etc/bash_completion.d/${PORTNAME} \
		share/fish/completions/${PORTNAME}.fish \
		share/zsh/site-functions/_${PORTNAME}
PORTDOCS=	NOTICE.whalesong THIRD_PARTY_NOTICES.md

OPTIONS_DEFINE=	DOCS

post-patch:
	@${REINPLACE_CMD} -e 's|%%PREFIX%%|${PREFIX}|' \
		-e 's|%%PKGBASE%%|${PKGBASE}|' \
		${WRKSRC}/crates/paths/src/lib.rs \
		${WRKSRC}/crates/release/src/autoupdate.rs \
		${WRKSRC}/crates/release/src/install.rs \
		${WRKSRC}/crates/release/src/installs.rs
.for c in app-server cli engine tui
	@${CP} ${WRKSRC}/crates/${c}/Cargo.toml ${WRKSRC}/crates/${c}/Cargo.toml.orig
.endfor

post-build:
	@${MKDIR} ${WRKDIR}/completions
.for sh in bash fish zsh
	${SETENV} HOME=${WRKDIR} CODEWHALE_TELEMETRY=0 \
		${CARGO_TARGET_DIR}/*/${PORTNAME} completion ${sh} > \
		${WRKDIR}/completions/${PORTNAME}.${sh}
.endfor

do-install:
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/*/${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin
	${LN} -s ${PORTNAME} ${STAGEDIR}${PREFIX}/bin/codew
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/bash_completion.d \
		${STAGEDIR}${PREFIX}/share/fish/completions \
		${STAGEDIR}${PREFIX}/share/zsh/site-functions
	${INSTALL_DATA} ${WRKDIR}/completions/${PORTNAME}.bash \
		${STAGEDIR}${PREFIX}/etc/bash_completion.d/${PORTNAME}
	${INSTALL_DATA} ${WRKDIR}/completions/${PORTNAME}.fish \
		${STAGEDIR}${PREFIX}/share/fish/completions/${PORTNAME}.fish
	${INSTALL_DATA} ${WRKDIR}/completions/${PORTNAME}.zsh \
		${STAGEDIR}${PREFIX}/share/zsh/site-functions/_${PORTNAME}

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/THIRD_PARTY_NOTICES.md ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/pet/NOTICE \
		${STAGEDIR}${DOCSDIR}/NOTICE.whalesong

.include <bsd.port.mk>
