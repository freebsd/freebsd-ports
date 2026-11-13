PORTNAME=	luckybackup
DISTVERSION=	0.6.0
CATEGORIES=	sysutils

MAINTAINER=	kenrap@FreeBSD.org
COMMENT=	Qt frontend to the backup utility rsync
WWW=		https://luckybackup.sourceforge.net/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/license/gpl.txt

RUN_DEPENDS=	pkexec:sysutils/polkit \
		rsync:net/rsync

USES=		compiler:c++17-lang gl qmake qt:6

USE_GITHUB=	yes
GH_ACCOUNT=	kenrap
GH_TAGNAME=	${PORTNAME}-${DISTVERSION}

USE_GL=		gl opengl
USE_QT=		base

post-patch:
	${REINPLACE_CMD} -e 's|/usr|$$$${PREFIX}|g' -e '/INSTALLS/s|debianmenu ||' \
		-e 's|QMAKE_STRIP.*|QMAKE_STRIP = ${STRIP_CMD}|g' \
		${WRKSRC}/luckybackup.pro
	${REINPLACE_CMD} -e 's|/usr/bin/||g' -e 's|/usr/share/pixmaps/||g' \
		${WRKSRC}/menu/*.desktop
	${REINPLACE_CMD} -e 's|/usr|${LOCALBASE}|g' \
		${WRKSRC}/src/executenow.cpp
	${REINPLACE_CMD} -e 's|/usr|${PREFIX}|g' \
		${WRKSRC}/menu/luckybackup-pkexec \
		${WRKSRC}/menu/net.luckybackup.su.policy \
		${WRKSRC}/src/global.cpp \
		${WRKSRC}/src/scheduleDialog.cpp

.include <bsd.port.mk>
