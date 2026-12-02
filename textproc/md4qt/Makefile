PORTNAME=	md4qt
PORTVERSION=	5.5.0
CATEGORIES=	textproc
MASTER_SITES=	KDE/stable/md4qt/${PORTVERSION}/

MAINTAINER=	kde@FreeBSD.org
COMMENT=	C++ library for parsing Markdown
WWW=		https://invent.kde.org/libraries/md4qt

USES=		cmake kde qt:6 tar:xz
USE_KDE=	ecm:build
USE_QT=		base

CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	BUILD_MD4QT_TESTS

PLIST_SUB=	SHLIB_VER=${PORTVERSION:R} \
		SHLIB_VERSION=${PORTVERSION}

.include <bsd.port.mk>
