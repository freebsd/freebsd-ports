PORTNAME=	docker-credential-pass
DISTVERSIONPREFIX=	v
DISTVERSION=	0.9.14
CATEGORIES=	sysutils

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Helper to use sysutils/password-store as Docker credentials store
WWW=		https://github.com/docker/docker-credential-helpers

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	${LOCALBASE}/bin/pass:sysutils/password-store

USES=		cpe go:modules
CPE_VENDOR=	docker
CPE_PRODUCT=	credential_helpers
USE_GITHUB=	yes
GH_ACCOUNT=	docker
GH_PROJECT=	docker-credential-helpers

GO_PKGNAME=	github.com/docker/docker-credential-helpers
GO_TARGET=	./pass/cmd:${PORTNAME}
GO_LDFLAGS=	-X ${GO_PKGNAME}/credentials.Name=${PORTNAME} \
		-X ${GO_PKGNAME}/credentials.Version=${DISTVERSIONFULL}

PLIST_FILES=	bin/docker-credential-pass

.include <bsd.port.mk>
