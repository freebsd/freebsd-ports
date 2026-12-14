PORTNAME=	vhs
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.0
CATEGORIES=	graphics

MAINTAINER=	dtxdf@FreeBSD.org
COMMENT=	Your CLI home video recorder
WWW=		https://github.com/charmbracelet/vhs

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	bash>0:shells/bash \
		ffmpeg>0:multimedia/ffmpeg

USES=		go:modules

GO_MODULE=	charm.land/vhs/v2
GO_BUILDFLAGS=	-ldflags "\
			-X 'main.Version=${DISTVERSIONPREFIX}${DISTVERSION}' \
			-X 'main.CommitSHA=${GITID}'"

PLIST_FILES=	bin/vhs

# Run 'git checkout ${DISTVERSIONPREFIX}${DISTVERSION} && git rev-parse HEAD'
# in the VHS repository to get the value of GITID.
GITID=		dda4e9dbce343ab80b19d871f319068513817140

.include <bsd.port.mk>
