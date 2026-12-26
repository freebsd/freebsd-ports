PORTNAME=	mediamtx
DISTVERSIONPREFIX=	v
DISTVERSION=	1.23.0
CATEGORIES=	multimedia net
MASTER_SITES+=	https://github.com/video-dev/hls.js/releases/download/v1.7.5/:hlsjs \
		https://github.com/bluenviron/mediamtx-ui/releases/download/v1.0.1/:webui
DISTFILES+=	release.zip:hlsjs mediamtx-ui.tar.gz:webui

MAINTAINER=	daniel.engberg.lists@pyret.net
COMMENT=	Ready-to-use RTSP / RTMP / LL-HLS / WebRTC server and proxy that allows to read, publish and proxy video and audio streams
WWW=		https://github.com/bluenviron/mediamtx

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules
GO_MODULE=	github.com/bluenviron/mediamtx

USE_RC_SUBR=	mediamtx
CGO_ENABLED=	0

USERS=		mediamtx
GROUPS=		mediamtx

SUB_LIST=	USER=${USERS} GROUP=${GROUPS}

post-extract:
	${MV} ${WRKDIR}/dist/hls.min.js ${WRKSRC}/internal/servers/hls
	${MKDIR} ${WRKSRC}/internal/ui/build
	${MV} ${WRKDIR}/index.html ${WRKSRC}/internal/ui/build
	${MV} ${WRKDIR}/_app ${WRKSRC}/internal/ui/build
	${RM} -r ${WRKSRC}/internal/staticsources/rpicamera

pre-configure:
	${ECHO} ${DISTVERSIONFULL} > ${WRKSRC}/internal/core/VERSION

post-install:
	${INSTALL_DATA} ${WRKSRC}/mediamtx.yml ${STAGEDIR}${PREFIX}/etc/mediamtx.yml.sample
	
.include <bsd.port.mk>
