PORTNAME=	treemd
DISTVERSIONPREFIX=	v
DISTVERSION=	0.13.0
PORTREVISION=	0
CATEGORIES=	sysutils

MAINTAINER=	nivit@FreeBSD.org
COMMENT=	TUI/CLI markdown navigator with tree-based structural navigation
WWW=		https://github.com/epistates/treemd

LICENSE=	0BSD Apache-2.0 BSD-2-Clause BSL-1.0 CC0-1.0 ISC MIT MPL-2.0 \
		Unlicense Zlib
LICENSE_COMB=	multi

LIB_DEPENDS=	libonig.so:devel/oniguruma

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	epistates

PLIST_FILES=	bin/treemd
PORTDOCS=	QUERY_LANGUAGE.md

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/docs/QUERY_LANGUAGE.md ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
