PORTNAME=	flyctl
DISTVERSIONPREFIX=	v
DISTVERSION=	0.5.27
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	owlandrews@protonmail.com
COMMENT=	Command line interface for Fly.io
WWW=		https://fly.io

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

TEST_DEPENDS=	rubygem-bundler>0:sysutils/rubygem-bundler \
		rubygem-rake>0:devel/rubygem-rake

USES=		go:1.27+,modules

_BUILD_DATE=	$$(date -u '+%Y-%m-%dT%H:%M:%SZ')

GO_MODULE=	github.com/superfly/flyctl
GO_TARGET=	.
CGO_ENABLED=	0
GO_LDFLAGS=	-X ${GO_MODULE}/internal/buildinfo.buildDate='${_BUILD_DATE}' \
		-X ${GO_MODULE}/internal/buildinfo.branchName=${DISTVERSIONFULL}

PLIST_FILES=	bin/flyctl

.include <bsd.port.mk>
