PORTNAME=	fceux
DISTVERSIONPREFIX=	v
DISTVERSION=	2.8.0
CATEGORIES=	emulators games

MAINTAINER=	fuz@FreeBSD.org
COMMENT=	NES emulator
WWW=		https://fceux.com

LICENSE=	GPLv2 MIT
LICENSE_COMB=	multi
LICENSE_FILE_GPLv2=	${WRKSRC}/COPYING
LICENSE_FILE_MIT=	${WRKSRC}/src/rcheevos/LICENSE

LIB_DEPENDS=	libminizip.so:archivers/minizip \
		libvulkan.so:graphics/vulkan-loader

USES=		cmake desktop-file-utils gl libarchive lua:51 pkgconfig qt:6 sdl
USE_GITHUB=	yes
GH_ACCOUNT=	TASEmulators
USE_GL=		gl glu
USE_QT=		base declarative
USE_SDL=	sdl2

CFLAGS+=	-DPUBLIC_RELEASE
CMAKE_ON+=	GLVND QHELP QT6

OPTIONS_DEFINE=		DOCS FFMPEG X264 X265
OPTIONS_DEFAULT=	FFMPEG X264 X265
DOCS_CMAKE_BOOL=	QHELP
DOCS_USE=		qt=tools
FFMPEG_LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg
X264_LIB_DEPENDS=	libx264.so:multimedia/libx264
X265_LIB_DEPENDS=	libx265.so:multimedia/x265

pre-configure:
	${REINPLACE_CMD} -e 's,/usr,${PREFIX},' ${WRKSRC}/fceux.desktop
	${REINPLACE_CMD} -e 's:%%PKGNAME%%:${PKGNAME}:' ${WRKSRC}/scripts/genGitHdr.sh
	${REINPLACE_CMD} -e 's,/usr,${PREFIX},' ${WRKSRC}/src/drivers/Qt/HelpPages.cpp

pre-build-DOCS-on:
	${SETENV} QHELPGENERATOR=${QHELPGENERATOR} PROJECT_ROOT=${WRKSRC} ${SH} ${WRKSRC}/scripts/unix_make_docs.sh

post-install:
	${RM} ${STAGEDIR}${DATADIR}/*.dll
	${RM} ${STAGEDIR}${DATADIR}/*.chm
	# currently broken and not shipped
	${RM} ${STAGEDIR}${PREFIX}/share/man/man6/fceux-net-server.6
	# packaged through the license framework
	${RM} ${STAGEDIR}${DOCSDIR}/rcheevos-LICENSE
	${RMDIR} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
