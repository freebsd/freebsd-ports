PORTNAME=	parla
DISTVERSION=	0.14.0
PORTREVISION=	0
CATEGORIES=	net-im

MAINTAINER=	feld@FreeBSD.org
COMMENT=	Native Gnome DeltaChat client
WWW=		https://github.com/trufae/parla

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libjson-glib-1.0.so:devel/json-glib

RUN_DEPENDS=	deltachat-rpc-server>0:net/deltachat-rpc-server
USES=		desktop-file-utils gnome meson pkgconfig shebangfix vala:build

USE_GNOME=	gdkpixbuf gtk40 libadwaita

USE_GITHUB=	yes
GH_ACCOUNT=	trufae

# Disable as updates must come through pkg
# and video calls not yet validated on FreeBSD
# glottie requires a git subproject right now and fails too
MESON_ARGS=	-Dupdate_checks=false -Dvideo_calls=disabled -Dglottie=disabled

# WebXDC completely unsupported on FreeBSD at this time as the webkitgtk does
# not sandbox on FreeBSD which creates a potential security vulnerability
# if a user opens malicious WebXDC apps
#OPTIONS_DEFINE=	WEBXDC
#OPTIONS_DEFAULT=
#WEBXDC_DESC=	Allow running WebXDC apps
#WEBXDC_LIB_DEPENDS=	libwebkitgtk-6.0.so:www/webkit2-gtk@60
#WEBXDC_MESON_OFF=	-Dwebxdc=false

.include <bsd.port.mk>
