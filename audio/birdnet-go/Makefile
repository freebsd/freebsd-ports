PORTNAME=	birdnet-go
DISTVERSION=	20261122
CATEGORIES=	audio
MASTER_SITES=	LOCAL/ahze/${PORTNAME}/:frontend
DISTFILES=	${PORTNAME}-${DISTVERSION}.frontend.tar.xz:frontend

MAINTAINER=	ahze@FreeBSD.org
COMMENT=	Self-hosted realtime soundscape analyzer for birds and wildlife
WWW=		https://github.com/tphakala/birdnet-go

LICENSE=	CC-BY-NC-SA-4.0
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	${LOCALBASE}/lib/libonnxruntime.so:misc/onnxruntime

USES=		go:1.27+,modules
USE_GITHUB=	yes
GH_ACCOUNT=	tphakala
USE_RC_SUBR=	birdnet_go

GO_MOD_DIST=	github
GO_MODULE=	github.com/tphakala/${PORTNAME}
GO_TARGET=	.:${PORTNAME}
GO_BUILDFLAGS=	-tags ${_GO_TAGS} \
		-ldflags "-s -w -X 'main.version=${DISTVERSION}'"

SUB_FILES=	pkg-message

PLIST_FILES=	bin/${PORTNAME}

OPTIONS_DEFINE=		FFMPEG OPENVINO
OPTIONS_DEFAULT=	FFMPEG OPENVINO

FFMPEG_DESC=		FFmpeg support for RTSP and audio stream ingestion
FFMPEG_RUN_DEPENDS=	ffmpeg:multimedia/ffmpeg

OPENVINO_DESC=		OpenVINO backend support (Intel iGPU/CPU acceleration)
OPENVINO_BUILD_DEPENDS=	${LOCALBASE}/include/openvino/c/openvino.h:devel/openvino
OPENVINO_VARS=		_GO_TAGS=notflite,noembed,openvino \
			GO_ENV+=CGO_CFLAGS=-I${LOCALBASE}/include
OPENVINO_VARS_OFF=	_GO_TAGS=notflite,noembed

post-extract:
	${CP} ${FILESDIR}/resource_monitor_freebsd.go \
		${WRKSRC}/internal/datastore/resource_monitor_freebsd.go

pre-build:
	@${RM} -r ${WRKSRC}/frontend/dist
	@${MKDIR} ${WRKSRC}/frontend/dist
	@cd ${WRKDIR}/frontend/dist && ${COPYTREE_SHARE} . ${WRKSRC}/frontend/dist

.include <bsd.port.mk>
