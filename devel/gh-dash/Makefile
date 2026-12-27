PORTNAME=	gh-dash
DISTVERSIONPREFIX=	v
DISTVERSION=	4.28.1
CATEGORIES=	devel

MAINTAINER=	longros@FreeBSD.org
COMMENT=	Terminal dashboard for GitHub pull requests and issues
WWW=		https://www.gh-dash.dev/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	gh:devel/gh
TEST_DEPENDS=	git:devel/git

USES=		go:1.27+,modules

GO_MODULE=	github.com/dlvhdr/gh-dash/v4
GO_BUILDFLAGS=	-tags=nodbus \
		-ldflags="-s -w -X ${GO_MODULE}/cmd.Version=${DISTVERSION}"

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
