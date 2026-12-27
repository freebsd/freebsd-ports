PORTNAME=	faro
DISTVERSIONPREFIX=	v
DISTVERSION=	0.2.1
CATEGORIES=	net-im

MAINTAINER=	dch@FreeBSD.org
COMMENT=	Terminal client for Signal, built for people who live in tmux
WWW=		https://getfaro.dev

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	protoc:devel/protobuf

# openssl-sys must stay in Makefile.crates even though nothing compiles it.
# cargo.mk exports OPENSSL_LIB_DIR and OPENSSL_INCLUDE_DIR only while it is
# listed, and libsqlite3-sys needs both to build its bundled SQLCipher
# against base OpenSSL. openssl-src must stay absent, or cargo.mk warns about
# a vendored OpenSSL.
USES=		cargo ssl

USE_GITHUB=	yes
GH_ACCOUNT=	harababurel

CARGO_INSTALL_PATH=	crates/faro

# presage depends on whisperfish's libsignal-service-rs, which faro replaces
# with harababurel's fork via [patch] in the workspace Cargo.toml.  The build
# cannot fetch the fork as a git source, so point the patch entry at the
# vendored checkout the crates framework extracts for it.
post-patch:
	@${REINPLACE_CMD} -e 's|libsignal-service = { git = "https://github.com/harababurel/libsignal-service-rs", rev = "0a50348fd485a96881fbf09b3271f49f27744d1c" }|libsignal-service = { path = "${WRKSRC_crate_libsignal-service}" }|' \
		${WRKSRC}/Cargo.toml

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.md \
		${WRKSRC}/THIRD_PARTY_NOTICES.md ${STAGEDIR}${DOCSDIR}

PLIST_FILES=	bin/faro
PORTDOCS=	README.md THIRD_PARTY_NOTICES.md

OPTIONS_DEFINE=		DOCS
OPTIONS_DEFAULT=	DOCS

.include <bsd.port.mk>
