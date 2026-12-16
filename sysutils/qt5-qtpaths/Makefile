PORTNAME=	qtpaths
PORTVERSION=	${QT5_VERSION}${QT5_KDE_PATCH}
CATEGORIES=	sysutils
PKGNAMEPREFIX=	qt5-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Command line client to QStandardPaths

USES=		compiler:c++11-lang cpe qmake:outsource qt-dist:5,tools
USE_QT=		core
CPE_PRODUCT=	qt
CPE_VERSION=	${PORTVERSION:C/p[0-9]+$//}

QT_BINARIES=	yes

.include <bsd.port.mk>
