PORTNAME=	xfce4-datetime-plugin
PORTVERSION=	0.8.3
PORTREVISION=	5
CATEGORIES=	x11-clocks xfce
MASTER_SITES=	XFCE/panel-plugins
DIST_SUBDIR=	xfce4

MAINTAINER=	xfce@FreeBSD.org
COMMENT=	Datetime panel plugin for the Xfce desktop
WWW=		https://goodies.xfce.org/projects/panel-plugins/xfce4-datetime-plugin

LICENSE=	GPLv2

DEPRECATED=	EOLed upstream, use clock plugin included with xfce4-panel
EXPIRATION_DATE=	2027-02-28

LIB_DEPENDS=	libharfbuzz.so:print/harfbuzz

USES=		compiler:c11 gettext-tools gmake gnome libtool pkgconfig \
		tar:bzip2 xfce
USE_GNOME=	cairo gdkpixbuf gtk30 intltool
USE_XFCE=	libmenu panel

GNU_CONFIGURE=	yes
INSTALL_TARGET=	install-strip

OPTIONS_DEFINE=		NLS
OPTIONS_SUB=		yes

NLS_CONFIGURE_ENABLE=	nls
NLS_USES=		gettext-runtime

.include <bsd.port.mk>
