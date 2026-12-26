PORTNAME=	biome
DISTVERSION=	2.6.12
CATEGORIES=	devel

MAINTAINER=	longros@FreeBSD.org
COMMENT=	Formatter and linter for JavaScript, TypeScript, JSON and CSS
WWW=		https://biomejs.dev/

LICENSE=	APACHE20 MIT
LICENSE_COMB=	dual
LICENSE_FILE_APACHE20=	${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE-MIT

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	biomejs
GH_TAGNAME=	@biomejs/biome@${DISTVERSION}

WRKSRC=		${WRKDIR}/${PORTNAME}--${GH_ACCOUNT}-${PORTNAME}-${DISTVERSION}

# shown by biome --version
CARGO_ENV=	BIOME_VERSION=${DISTVERSION}
CARGO_INSTALL_PATH=	crates/biome_cli

PLIST_FILES=	bin/biome

.include "Makefile.crates"
.include <bsd.port.mk>
