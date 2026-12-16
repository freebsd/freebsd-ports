PORTNAME=	docker-credential-pass
DISTVERSIONPREFIX=	v
DISTVERSION=	0.6.4
PORTREVISION=	48
CATEGORIES=	sysutils

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Helper to use sysutils/password-store as Docker credentials store
WWW=		https://github.com/docker/docker-credential-helpers

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	${LOCALBASE}/bin/pass:sysutils/password-store

USES=		cpe go
CPE_VENDOR=	docker
CPE_PRODUCT=	credential_helpers

GO_PKGNAME=	github.com/docker/docker-credential-helpers
GO_TARGET=	./pass/cmd:${PORTNAME}

USE_GITHUB=	yes
GH_ACCOUNT=	docker
GH_PROJECT=	docker-credential-helpers

PLIST_FILES=	bin/docker-credential-pass

.include <bsd.port.mk>
