PORTNAME=	serialbus
PORTVERSION=	${QT5_VERSION}${QT5_KDE_PATCH}
CATEGORIES=	comms
PKGNAMEPREFIX=	qt5-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Qt functions to access industrial bus systems

USES=		compiler:c++11-lib cpe perl5 qmake qt-dist:5,serialbus
USE_PERL5=	extract
USE_QT=		core network serialport buildtools:build
USE_LDCONFIG=	${PREFIX}/${QT_LIBDIR_REL}
CPE_PRODUCT=	qt
CPE_VERSION=	${PORTVERSION:C/p[0-9]+$//}
QT_BINARIES=	yes

.include <bsd.port.mk>
