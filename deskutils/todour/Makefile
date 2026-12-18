PORTNAME=	${GH_PROJECT:tl}
PORTVERSION=	2.22
PORTREVISION=	1
DISTVERSIONPREFIX=	v
CATEGORIES=	deskutils

MAINTAINER=	mizhka@FreeBSD.org
COMMENT=	Qt-based UI for editing of todo.txt files
WWW=		https://nerdur.com/todour-pl/

LICENSE=	GPLv2

USES=		qmake qt:6
USE_GITHUB=	yes
GH_ACCOUNT=	SverrirValgeirsson
GH_PROJECT=	Todour
GH_TUPLE=	gamecreature:QtAwesome:bc69390:gamecreature/QtAwesome \
		falceeffect:UGlobalHotkey:2edc485:falceeffect/UGlobalHotkey
USE_QT=		base tools:build

DESKTOP_ENTRIES="${GH_PROJECT}" "${COMMENT}" "${PORTNAME}" "${PORTNAME}" \
		"Utility;TextTools;" ${FALSE}

PLIST_FILES=	bin/${PORTNAME} \
		share/icons/hicolor/512x512/apps/${PORTNAME}.png

post-patch:
	@${REINPLACE_CMD} -e 's,$$$$system(perl ver.*,${PORTVERSION},' \
		${WRKSRC}/Todour.pro

do-install:
	${INSTALL_PROGRAM} ${INSTALL_WRKSRC}/Todour \
		${STAGEDIR}${PREFIX}/bin/${PORTNAME}
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/icons/hicolor/512x512/apps
	${INSTALL_DATA} ${INSTALL_WRKSRC}/todour.png \
		${STAGEDIR}${PREFIX}/share/icons/hicolor/512x512/apps/${PORTNAME}.png

.include <bsd.port.mk>
