PORTNAME=	lazymake
DISTVERSIONPREFIX=	v
DISTVERSION=	0.6.0
CATEGORIES=	devel

MAINTAINER=	olgeni@FreeBSD.org
COMMENT=	Terminal UI for browsing and executing Makefile targets
WWW=		https://github.com/rshelekhov/lazymake

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules

GO_MODULE=	github.com/rshelekhov/lazymake
GO_TARGET=	./cmd/lazymake
GO_LDFLAGS=	-X ${GO_MODULE}/version.Version=${DISTVERSION}

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
