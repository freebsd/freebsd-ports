PORTNAME=	go2rtc
DISTVERSIONPREFIX=	v
DISTVERSION=	1.10.0
CATEGORIES=	multimedia

MAINTAINER=	ahze@FreeBSD.org
COMMENT=	Camera streaming server supporting RTSP, WebRTC, HomeKit, FFmpeg, RTMP
WWW=		https://go2rtc.org/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
USE_GITHUB=	yes
GH_ACCOUNT=	AlexxIT
USE_RC_SUBR=	${PORTNAME}

GO_MOD_DIST=	github
GO_MODULE=	github.com/AlexxIT/${PORTNAME}
GO_BUILDFLAGS=	-ldflags "-s -w"

PLIST_FILES=	bin/${PORTNAME} \
		"@sample etc/${PORTNAME}.yaml.sample"

OPTIONS_DEFINE=		FFMPEG
OPTIONS_DEFAULT=	FFMPEG

FFMPEG_DESC=		FFmpeg support for transcoding and stream ingestion
FFMPEG_RUN_DEPENDS=	ffmpeg:multimedia/ffmpeg

post-install:
	${INSTALL_DATA} ${FILESDIR}/${PORTNAME}.yaml.sample \
		${STAGEDIR}${PREFIX}/etc/${PORTNAME}.yaml.sample

.include <bsd.port.mk>
