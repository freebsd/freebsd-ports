PORTNAME=	yaegi
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.1
CATEGORIES=	devel

MAINTAINER=	dch@FreeBSD.org
COMMENT=	Elegant Go Interpreter - a REPL for Go
WWW=		https://github.com/traefik/yaegi

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules

GO_MODULE=	github.com/traefik/yaegi/v2
GO_TARGET=	./cmd/yaegi:yaegi

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
