PORTNAME=	tiatracker
DISTVERSIONPREFIX=v
DISTVERSION=	1.3.1
CATEGORIES=	audio

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Music tracker for making Atari VCS 2600
WWW=		https://github.com/dionoid/tiatracker

LICENSE=	APACHE20 GPLv2
LICENSE_COMB=	multi
LICENSE_FILE_GPLv2=	${WRKSRC}/license.txt

USES=		compiler:c++17-lang gl pkgconfig qmake qt:6 sdl
USE_GITHUB=	yes
GH_ACCOUNT=	dionoid
USE_GL=		gl
USE_QT=		base
USE_SDL=	sdl2

DESKTOP_ENTRIES=	"TIATracker" \
			"${COMMENT}" \
			"tt_icon" \
			"TIATracker" \
			"AudioVideo;AudioVideoEditing;" \
			false

PORTDOCS=	TIATracker_Revision.odp TIATracker_manual.odt

OPTIONS_DEFINE=	DOCS EXAMPLES

# Default resources are copied from here to the user's Documents folder
post-patch:
	@${REINPLACE_CMD} -e 's|"../../share/tiatracker"|"${DATADIR}"|' \
		${WRKSRC}/applicationdata.cpp

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/TIATracker ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/graphics/tt_icon.png \
		${STAGEDIR}${PREFIX}/share/pixmaps
	@${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/data/keymap.cfg \
		${WRKSRC}/data/TIATracker_manual.pdf ${STAGEDIR}${DATADIR}
	(cd ${WRKSRC} && ${COPYTREE_SHARE} "guides instruments player" \
		${STAGEDIR}${DATADIR} "! -name *\.orig")

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/manual/TIATracker_manual.odt \
		${WRKSRC}/manual/Talk_Revision/TIATracker_Revision.odp \
		${STAGEDIR}${DOCSDIR}

do-install-EXAMPLES-on:
	(cd ${WRKSRC} && ${COPYTREE_SHARE} songs ${STAGEDIR}${DATADIR})

.include <bsd.port.mk>
