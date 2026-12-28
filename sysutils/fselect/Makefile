PORTNAME=	fselect
DISTVERSION=	0.10.5
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Find files with SQL-like queries
WWW=		https://github.com/jhspetersson/fselect

LICENSE=	Apache-2.0 MIT
LICENSE_COMB=	dual
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE-MIT

LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	jhspetersson

CARGO_FEATURES=	--no-default-features

PLIST_FILES=	bin/${PORTNAME} \
		share/bash-completion/completions/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz
_DOCS=		docs/usage.md README.md
PORTDOCS=	${_DOCS:T}

OPTIONS_DEFINE=		DOCS GIT INTERACTIVE MKV USERS
OPTIONS_DEFAULT=	GIT INTERACTIVE MKV USERS

GIT_DESC=		Query Git status fields of files
INTERACTIVE_DESC=	Interactive mode with line editing
MKV_DESC=		Duration of Matroska and WebM videos
USERS_DESC=		Query with 'user' and 'group' fields

GIT_LIB_DEPENDS=	libgit2.so:devel/libgit2
GIT_VARS=		CARGO_FEATURES+=git
INTERACTIVE_VARS=	CARGO_FEATURES+=interactive
MKV_VARS=		CARGO_FEATURES+=mkv
USERS_VARS=		CARGO_FEATURES+=users

.include <bsd.port.options.mk>

.if ${ARCH} == powerpc
LIB_DEPENDS+=	libatomic.so:lang/gcc${GCC_DEFAULT}
LDFLAGS+=	-L${LOCALBASE}/lib/gcc${GCC_DEFAULT} -latomic
.endif

post-install:
	${INSTALL_MAN} ${WRKSRC}/docs/${PORTNAME}.1 ${STAGEDIR}${PREFIX}/share/man/man1
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/bash-completion/completions
	${INSTALL_DATA} ${WRKSRC}/${PORTNAME}-completion.bash \
		${STAGEDIR}${PREFIX}/share/bash-completion/completions/${PORTNAME}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC} && ${INSTALL_DATA} ${_DOCS} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
