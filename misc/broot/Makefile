PORTNAME=	broot
DISTVERSIONPREFIX=	v
DISTVERSION=	1.63.0
PORTREVISION=	1
CATEGORIES=	misc

MAINTAINER=	eduardo@FreeBSD.org
COMMENT=	Quick and easy new way to see and navigate directory trees
WWW=		https://dystroy.org/broot/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	canop

SUB_FILES=	pkg-message
PLIST_FILES=	bin/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz
PORTDOCS=	CHANGELOG.md README.md features.md

OPTIONS_DEFINE=		CLIPBOARD DOCS
OPTIONS_DEFAULT=	CLIPBOARD

CLIPBOARD_DESC=	Enable terminal X11 clipboard support
CLIPBOARD_VARS=	CARGO_FEATURES+=clipboard

_BUILD_DATE=	$$(date -r $$(grep TIMESTAMP ${DISTINFO_FILE} | \
		${SED} -e 's/[^0-9]//g') '+%Y/%m/%d')

post-patch:
	@${REINPLACE_CMD} -e 's|#version|${DISTVERSION}|g' \
		-e "s|#date|${_BUILD_DATE}|g" \
		${WRKSRC}/man/page

post-install:
	${INSTALL_MAN} ${WRKSRC}/man/page \
		${STAGEDIR}${PREFIX}/share/man/man1/${PORTNAME}.1

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} \
		${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
