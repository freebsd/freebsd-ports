PORTNAME=	concourse
DISTVERSIONPREFIX=	v
DISTVERSION=	8.3.4
CATEGORIES=	misc

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Automation system written in Go
WWW=		https://concourse-ci.org/ \
		https://github.com/concourse/concourse

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE.md

USES=		cpe go:modules
USE_GITHUB=	yes

GO_MOD_DIST=	github
GO_MODULE=	github.com/concourse/concourse
GO_TARGET=	./cmd/concourse \
		./fly

CPE_VENDOR=	pivotal_software

PLIST_FILES=	bin/concourse \
		bin/fly

CONFLICTS_INSTALL=	concourse-fly fly # bin/fly

# tests as of 8.3.4: web and baggageclaim tests pass, worker/runtime/runtimefakes fails to compile, atc tests fail to initialize database

.include <bsd.port.mk>
