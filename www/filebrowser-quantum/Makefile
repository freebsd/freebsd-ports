PORTNAME=	filebrowser-quantum
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.1
PORTREVISION=	2
PORTEPOCH=	1
CATEGORIES=	www
MASTER_SITES=	LOCAL/dtxdf/${PORTNAME}/:assets
# For instructions on how to create assets:
#   https://github.com/DtxdF/port-assets-makejails/tree/main/filebrowser-quantum
DISTFILES=	${PORTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-${FILEBROWSER_QUANTUM_CHANNEL}.frontend${EXTRACT_SUFX}:assets \
		${PORTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-${FILEBROWSER_QUANTUM_CHANNEL}.vendor${EXTRACT_SUFX}:assets

MAINTAINER=	dtxdf@FreeBSD.org
COMMENT=	Web File Browser
WWW=		https://filebrowserquantum.com \
		https://github.com/gtsteffaniak/filebrowser

LICENSE=	APACHE20

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	module modernc.org/sqlite only supported on aarch64 and amd64

USES=		cpe go:1.27+,modules
USE_GITHUB=	yes
CPE_VENDOR=	filebrowserquantum
CPE_PRODUCT=	filebrowser_quantum
GH_ACCOUNT=	gtsteffaniak
GH_PROJECT=	filebrowser
GH_TAGNAME=	${DISTVERSIONPREFIX}${DISTVERSION}-${FILEBROWSER_QUANTUM_CHANNEL}

USE_RC_SUBR=	${PORTNAME}

GO_TARGET=	./main.go:${PORTNAME}
GO_BUILDFLAGS=	-ldflags "\
			-X 'github.com/gtsteffaniak/filebrowser/backend/common/version.Version=${DISTVERSIONPREFIX}${DISTVERSION}-${FILEBROWSER_QUANTUM_CHANNEL}' \
			-X 'github.com/gtsteffaniak/filebrowser/backend/common/version.CommitSHA=${GITID}'"

SUB_FILES=	${PORTNAME}.yaml
SUB_LIST=	USER=${FILEBROWSER_QUANTUM_USER}

WRKSRC_SUBDIR=	backend

PLIST_SUB=	GROUP=${FILEBROWSER_QUANTUM_USER} \
		USER=${FILEBROWSER_QUANTUM_GROUP}

OPTIONS_DEFINE=		FFMPEG
OPTIONS_DEFAULT=	FFMPEG

FFMPEG_DESC=	Enable video thumbnail generation support

FFMPEG_RUN_DEPENDS=	ffmpeg>=0:multimedia/ffmpeg

# Run 'git checkout ${DISTVERSIONPREFIX}${DISTVERSION}-${FILEBROWSER_QUANTUM_CHANNEL} && git rev-parse HEAD'
# in the FileBrowser Quantum repository to get the value of GITID.
GITID=		aa4dd3a

FILEBROWSER_QUANTUM_USER=	www
FILEBROWSER_QUANTUM_GROUP=	${FILEBROWSER_QUANTUM_USER}
FILEBROWSER_QUANTUM_CHANNEL=	stable

post-extract:
	@${MKDIR} ${WRKSRC}/vendor
	@cd ${WRKDIR}/filebrowser-quantum-vendor && ${COPYTREE_SHARE} . ${WRKSRC}/vendor
	@${MKDIR} ${WRKSRC}/internal/web/embed
	@cd ${WRKDIR}/filebrowser-quantum-frontend && ${COPYTREE_SHARE} . ${WRKSRC}/internal/web/embed

post-install:
	@${MKDIR} ${STAGEDIR}/var/db/${PORTNAME}
	@${MKDIR} ${STAGEDIR}${WWWDIR}
	${INSTALL_DATA} ${WRKDIR}/${PORTNAME}.yaml ${STAGEDIR}${PREFIX}/etc/${PORTNAME}.yaml.sample
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d
	${INSTALL_DATA} ${FILESDIR}/newsyslog.conf ${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d/${PORTNAME}.conf.sample

.include <bsd.port.mk>
