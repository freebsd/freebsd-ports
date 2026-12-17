PORTNAME=	certigo
DISTVERSIONPREFIX=	v
DISTVERSION=	1.18.2
CATEGORIES=	security

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Utility to examine and validate certificates
WWW=		https://github.com/square/certigo

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
GO_MODULE=	github.com/square/certigo

GO_LDFLAGS=	-X ${GO_MODULE}/cli.version=${DISTVERSION}

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
