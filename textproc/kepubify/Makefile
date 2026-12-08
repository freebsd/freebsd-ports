PORTNAME=	kepubify
DISTVERSIONPREFIX=	v
DISTVERSION=	5.0.0
PORTREVISION=	1
CATEGORIES=	textproc converters

MAINTAINER=	fuz@FreeBSD.org
COMMENT=	EPUB to KEPUB converter
WWW=		https://pgaskin.net/kepubify

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
GO_MODULE=	github.com/pgaskin/kepubify/v5

GO_TARGET=	.:kepubify
GO_BUILDFLAGS=	-ldflags '-X main.version=${DISTVERSIONPREFIX}${DISTVERSION}'
PLIST_FILES=	bin/kepubify

.include <bsd.port.mk>
