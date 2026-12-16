PORTNAME=	tldx
DISTVERSIONPREFIX=	v
DISTVERSION=	1.6.1
PORTREVISION=	1
CATEGORIES=	dns

MAINTAINER=	nxjoseph@FreeBSD.org
COMMENT=	Domain Availability Research Tool
WWW=		https://github.com/brandonyoungdev/tldx

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules

GO_MODULE=	github.com/brandonyoungdev/tldx
GO_BUILDFLAGS+=	-ldflags="-s -w -X github.com/brandonyoungdev/tldx/cmd.Version=${DISTVERSIONFULL}"

PLIST_FILES=	bin/tldx

.include <bsd.port.mk>
