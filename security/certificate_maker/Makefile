PORTNAME=	certificate_maker
DISTVERSIONPREFIX=	v
DISTVERSION=	1.10.2
PORTREVISION=	1
CATEGORIES=	security

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Certificate creation utility for Fulcio
WWW=		https://www.sigstore.dev/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules

GO_MODULE=	github.com/sigstore/fulcio
GO_BUILDFLAGS=	-ldflags="-X \
		sigs.k8s.io/release-utils/version.gitVersion=${DISTVERSIONPREFIX}${DISTVERSION}"
GO_TARGET=	./cmd/${PORTNAME}

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
