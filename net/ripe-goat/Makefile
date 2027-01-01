PORTNAME=	ripe-goat
DISTVERSIONPREFIX=	v
DISTVERSION=	1.0.0
CATEGORIES=	net
DIST_SUBDIR=	goat

MAINTAINER=	mzar@FreeBSD.org
COMMENT=	Go (RIPE) Atlas Tools - CLI & API Wrapper
WWW=		https://github.com/robert-kisteleki/goat

LICENSE=	BSD-2-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
GO_MODULE=	github.com/robert-kisteleki/goat
GO_TARGET=	./cmd/goat

PLIST_FILES=	bin/goat

.include <bsd.port.mk>
