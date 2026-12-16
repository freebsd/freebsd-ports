PORTNAME=	phonon
DISTVERSION=	0.12.0
PORTREVISION=	5
CATEGORIES=	multimedia kde
MASTER_SITES=	KDE/stable/${PORTNAME}/${PORTNAME}-backend-${PHONON_PLUGIN}/${DISTVERSION}
PKGNAMESUFFIX=	-${PHONON_PLUGIN}-qt6
DISTNAME=	${PORTNAME}-backend-${PHONON_PLUGIN}-${DISTVERSION}
DIST_SUBDIR=	KDE/phonon

MAINTAINER=	kde@FreeBSD.org
COMMENT=	VLC backend for Phonon
WWW=		https://userbase.kde.org/Phonon

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/COPYING.LIB

LIB_DEPENDS=	libvlc.so:multimedia/vlc

USES=		cmake gl kde:6 pkgconfig qt:6 tar:xz
USE_GL=		opengl
USE_KDE=	phonon ecm:build
USE_QT=		base tools:build

CMAKE_OFF=	PHONON_BUILD_QT5

PHONON_PLUGIN=	vlc

.include <bsd.port.mk>
