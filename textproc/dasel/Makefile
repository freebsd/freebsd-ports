PORTNAME=	dasel
DISTVERSIONPREFIX=	v
DISTVERSION=	3.11.2
PORTREVISION=	3
CATEGORIES=	textproc

MAINTAINER=	adamw@FreeBSD.org
COMMENT=	Query/transform/modify JSON, TOML, YAML and more
WWW=		https://github.com/TomWright/dasel

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe go:modules

CPE_VENDOR=	tomwright

GO_MODULE=	github.com/tomwright/dasel/v3
GO_TARGET=	./cmd/dasel
GO_BUILDFLAGS=	-tags noupdater
GO_LDFLAGS=	-X ${GO_MODULE}/internal.Version=${DISTVERSION}

PLIST_FILES=	bin/dasel
PORTDOCS=	CHANGELOG.md README.md

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC} && ${INSTALL_DATA} ${PORTDOCS} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
