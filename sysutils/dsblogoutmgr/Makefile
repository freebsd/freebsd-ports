PORTNAME=	dsblogoutmgr
PORTVERSION=	1.3.2
PORTREVISION=	3
CATEGORIES=	sysutils
MASTER_SITES=	http://freeshell.de/~mk/download/

MAINTAINER=	mk@nic-nac-project.org
COMMENT=	Graphical logout manager
WWW=		https://freeshell.de/~mk/projects/dsblogoutmgr.html

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		compiler:c++17-lang gl qmake qt:6 tar:tgz

USE_GL=		gl
USE_QT=		base tools:build

OPTIONS_DEFINE=	METALOCK

METALOCK_DESC=	Use metalock for locking the screen

METALOCK_RUN_DEPENDS=	metalock:x11/metalock

post-patch:
	@${REINPLACE_CMD} -e 's|man/man|share/man/man|' ${WRKSRC}/dsblogoutmgr.pro
.for cpp in bgwin countdown delay mainwin timerwin
	@${REINPLACE_CMD} -e '/#include <QDesktopWidget>/d' \
		 ${WRKSRC}/src/${cpp}.cpp
.endfor

.include <bsd.port.mk>
