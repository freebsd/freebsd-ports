PORTNAME=	interactsh
PORTVERSION=	1.4.1
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	security

MAINTAINER=	danilo@FreeBSD.org
COMMENT=	OOB interaction gathering server and client library
WWW=		https://github.com/projectdiscovery/interactsh

LICENSE=	MIT

USES=		cpe go:modules

CPE_VENDOR=	projectdiscovery

GO_MODULE=	github.com/projectdiscovery/${PORTNAME}
GO_TARGET=	./cmd/${PORTNAME}-server ./cmd/${PORTNAME}-client

PLIST_FILES=	bin/${PORTNAME}-server bin/${PORTNAME}-client

.include <bsd.port.mk>
