PORTNAME=	github-mcp-server
DISTVERSIONPREFIX=	v
DISTVERSION=	2.4.2
CATEGORIES=	devel

MAINTAINER=	longros@FreeBSD.org
COMMENT=	GitHub's official MCP server
WWW=		https://github.com/github/github-mcp-server

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules
GO_MODULE=	github.com/github/github-mcp-server/v2
GO_TARGET=	./cmd/github-mcp-server
GO_LDFLAGS=	-s -w -X main.version=${DISTVERSION}

PLIST_FILES=	bin/github-mcp-server

.include <bsd.port.mk>
