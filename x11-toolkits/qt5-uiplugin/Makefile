PORTNAME=	uiplugin
PORTVERSION=	${QT5_VERSION}${QT5_KDE_PATCH}
CATEGORIES=	x11-toolkits devel
PKGNAMEPREFIX=	qt5-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Custom Qt widget plugin interface for Qt Designer

USES=		compiler:c++17-lang cpe perl5 qmake qt-dist:5,tools
USE_PERL5=	extract
USE_QT=		core gui widgets \
		buildtools:build # syncqt
CPE_PRODUCT=	qt
CPE_VERSION=	${PORTVERSION:C/p[0-9]+$//}

BUILD_WRKSRC=	${WRKSRC}/src/designer/src/${PORTNAME}
INSTALL_WRKSRC=	${WRKSRC}/src/designer/src/${PORTNAME}

NO_ARCH=	yes

.include <bsd.port.mk>
