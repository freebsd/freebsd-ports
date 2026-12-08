PORTNAME=	qtdiag
PORTVERSION=	${QT5_VERSION}${QT5_KDE_PATCH}
CATEGORIES=	sysutils
PKGNAMEPREFIX=	qt5-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Tool for reporting diagnostic information about Qt and its environment

USES=		compiler:c++11-lang cpe qmake:outsource qt-dist:5,tools
USE_QT=		core gui network
CPE_PRODUCT=	qt
CPE_VERSION=	${PORTVERSION:C/p[0-9]+$//}

QT_BINARIES=	yes

.include <bsd.port.mk>
