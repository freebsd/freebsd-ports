PORTNAME=	md4qt
PORTVERSION=	5.4.4
CATEGORIES=	textproc
MASTER_SITES=	KDE/stable/md4qt/${PORTVERSION}/

MAINTAINER=	kde@FreeBSD.org
COMMENT=	C++ library for parsing Markdown
WWW=		https://invent.kde.org/libraries/md4qt

USES=		cmake kde qt:6 tar:xz
USE_KDE=	ecm:build
USE_QT=		base:build

CMAKE_OFF=	BUILD_MD4QT_TESTS

.include <bsd.port.mk>
