PORTNAME=	typescript
DISTVERSIONPREFIX=	v
DISTVERSION=	7.1.2
CATEGORIES=	lang

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	JavaScript with syntax for types
WWW=		https://www.typescriptlang.org/ \
		https://github.com/microsoft/TypeScript

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/../LICENSE.txt

USES=		cpe go:modules
CPE_VENDOR=	microsoft
CPE_PRODUCT=	typescript

USE_GITHUB=	yes
GH_ACCOUNT=	microsoft
GH_PROJECT=	TypeScript

GO_MOD_DIST=	https://raw.githubusercontent.com/${GH_ACCOUNT}/${GH_PROJECT}/${GH_TAGNAME}/tsc/
GO_MODULE=	github.com/${GH_ACCOUNT}/${GH_PROJECT}/tsc
GO_ENV+=	GOWORK=off
GO_TARGET=	./cmd/tsc
GO_LDFLAGS=	-w

CONFLICTS_INSTALL=	typescript-devel

WRKSRC_SUBDIR=	tsc

PORTDOCS=	CONTRIBUTING.md README.md SECURITY.md SUPPORT.md

OPTIONS_DEFINE=	DOCS

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/${PORTNAME}
	${MV} -f ${STAGEDIR}${PREFIX}/bin/tsc \
		${STAGEDIR}${PREFIX}/lib/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/internal/bundled/libs/lib.*.ts \
		${STAGEDIR}${PREFIX}/lib/${PORTNAME}
	${RLN} ${STAGEDIR}${PREFIX}/lib/${PORTNAME}/tsc \
		${STAGEDIR}${PREFIX}/bin/tsc

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${PORTDOCS:S|^|${WRKSRC}/../|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
