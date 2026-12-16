PORTNAME=	location
PORTVERSION=	${QT5_VERSION}${QT5_KDE_PATCH}
CATEGORIES=	devel
PKGNAMEPREFIX=	qt5-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Qt location module

USES=		compiler:c++11-lang cpe perl5 qmake:norecursive qt-dist:5,location
USE_PERL5=	build
USE_QT=		concurrent core dbus declarative gui network serialport \
		buildtools:build
USE_LDCONFIG=	${PREFIX}/${QT_LIBDIR_REL}
CPE_PRODUCT=	qt
CPE_VERSION=	${PORTVERSION:C/p[0-9]+$//}

.include <bsd.port.mk>
