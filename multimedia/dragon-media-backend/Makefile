PORTNAME=	dragon-media-backend
PORTVERSION=	0.90.1
PORTREVISION=	1
CATEGORIES=	multimedia
MASTER_SITES=	KDE/unstable/${PORTNAME}

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Qt C++ library intended for desktop music players
WWW=		https://invent.kde.org/libraries/dragon-media-backend

LIB_DEPENDS=	libpulse.so:audio/pulseaudio \
		libQCoro6Core.so:devel/qcoro \
		libkissfft-float.so:math/kissfft \
		libavformat.so:multimedia/ffmpeg \
		libpipewire-0.3.so:multimedia/pipewire \
		libcdio.so:sysutils/libcdio

USES=		cmake gettext-tools kde:6 pkgconfig qt:6 sdl tar:xz xorg
USE_KDE=	coreaddons i18n kio \
		ecm:build
USE_QT=		base declarative
USE_SDL=	sdl3
USE_XORG=	x11

USE_LDCONFIG=	yes

PLIST_SUB=	SHLIB_VERSION=${PORTVERSION}

.include <bsd.port.mk>
