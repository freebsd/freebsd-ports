PORTNAME=	dsbbatmon
DISTVERSION=	1.0.6
PORTREVISION=	2
CATEGORIES=	sysutils
MASTER_SITES=	http://freeshell.de/~mk/download/

MAINTAINER=	mk@nic-nac-project.org
COMMENT=	Qt battery monitor
WWW=		https://freeshell.de/~mk/projects/dsbbatmon.html

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		compiler:c++17-lang gl qmake qt:6 tar:tgz

USE_GL=		gl
USE_QT=		base tools:build

post-patch:
	${REINPLACE_CMD} -e '/#include <QDesktopWidget>/d' \
		 ${WRKSRC}/src/countdown.cpp

.include <bsd.port.mk>
