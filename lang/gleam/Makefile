PORTNAME=	gleam
DISTVERSIONPREFIX=	v
DISTVERSION=	1.19.2
PORTREVISION=	1
CATEGORIES=	lang

MAINTAINER=	dch@FreeBSD.org
COMMENT=	ML-flavoured type-safe language using Erlang's BEAM runtime
WWW=		https://gleam.run/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENCE

BROKEN_i386=	needs SSE or SSE2 type extensions to compile

TEST_DEPENDS=	erlang:lang/erlang

USES=		cargo cpe
USE_GITHUB=	yes
GH_ACCOUNT=	gleam-lang

CPE_VENDOR=	lpil

CARGO_UPDATE_ARGS=	--offline
RUSTFLAGS+=		--cap-lints=warn

PORTSCOUT=	limit:[0-9.]+

PLIST_FILES=	bin/gleam

PORTDOCS=	README.md

OPTIONS_DEFINE=	DOCS

do-build:
	(cd ${WRKSRC} && \
		env HOME=${WRKDIR} cargo install --path gleam-bin --force \
		--locked)

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/bin/
	${MV} ${WRKSRC}/target/release/gleam \
		${STAGEDIR}${PREFIX}/bin/

post-install-DOCS-on:
	(cd ${WRKSRC} && \
		${COPYTREE_SHARE} README.md ${STAGEDIR}${DOCSDIR})

do-test:
	(cd ${WRKSRC} && \
		gleam new hello && \
		cd hello && \
		gleam test)

.include <bsd.port.mk>
