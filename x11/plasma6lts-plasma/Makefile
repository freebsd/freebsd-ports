PORTNAME=	plasma
DISTVERSION=	${KDE_PLASMA_VERSION}
PORTREVISION=	2
CATEGORIES=	x11 kde kde-plasma6lts

MAINTAINER=	kde@FreeBSD.org
COMMENT=	KDE Plasma 6 LTS desktop environment (meta port)
WWW=		https://www.kde.org/plasma-desktop

USES=		kde:6 metaport qt:6
USE_KDE=	${_USE_PLASMA_ALL:Nplasma-pa:Nbreeze-gtk:Nkde-gtk-config}

OPTIONS_DEFINE=		GTK PULSEAUDIO
OPTIONS_DEFAULT=	${OPTIONS_DEFINE}

GTK_DESC=		Breeze widget theme for GTK2 and GTK3 applications
GTK_USE=		KDE=breeze-gtk:run,kde-gtk-config:run
PULSEAUDIO_DESC=	Plasma applet for audio volume management
PULSEAUDIO_USE=		KDE=plasma-pa:run

.include <bsd.port.mk>
