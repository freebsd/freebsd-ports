PORTNAME=	certstrap
DISTVERSIONPREFIX=	v
DISTVERSION=	1.4.1
CATEGORIES=	security

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Simple certificate manager to bootstrap a CA and a PKI
WWW=		https://github.com/square/certstrap

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
GO_MODULE=	github.com/square/certstrap

GO_LDFLAGS=	-X main.release=${DISTVERSION}

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
