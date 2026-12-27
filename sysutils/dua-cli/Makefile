PORTNAME=	dua-cli
DISTVERSIONPREFIX=	v
DISTVERSION=	3.2.0
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	adamw@FreeBSD.org
COMMENT=	View disk space usage and delete unwanted data, fast
WWW=		https://github.com/Byron/dua-cli

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	byron

PORTSCOUT=	skipv:5.0.1,5.0.2,6.0.0

PLIST_FILES=	bin/dua
PORTDOCS=	README.md

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/${PORTDOCS} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
