PORTNAME=	hyprlauncher
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.8
PORTREVISION=	2
CATEGORIES=	x11 wayland

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Multipurpose and versatile launcher / picker for Hyprland
WWW=		https://wiki.hypr.land/hypr-ecosystem/user/hyprlauncher/ \
		https://github.com/hyprwm/hyprlauncher

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	wayland-protocols>0:graphics/wayland-protocols
LIB_DEPENDS=	libhyprlang.so:devel/hyprlang \
		libhyprutils.so:devel/hyprutils \
		libhyprwire.so:devel/hyprwire \
		libicuuc.so:devel/icu \
		libhyprgraphics.so:graphics/hyprgraphics \
		libdrm.so:graphics/libdrm \
		libqalculate.so:math/libqalculate \
		libharfbuzz.so:print/harfbuzz \
		libxkbcommon.so:x11/libxkbcommon \
		libfontconfig.so:x11-fonts/fontconfig \
		libaquamarine.so:x11-toolkits/aquamarine \
		libhyprtoolkit.so:x11-toolkits/hyprtoolkit
RUN_DEPENDS=	wl-copy:x11/wl-clipboard

USES=		cmake gettext-runtime gl gnome pkgconfig xorg

USE_GITHUB=	yes
GH_ACCOUNT=	hyprwm

USE_XORG=	pixman
USE_GL=		glesv2
USE_GNOME=	cairo glib20 pango

LDFLAGS+=	-pthread

PLIST_FILES=	bin/${PORTNAME}

# XXX Drop after FreeBSD 14.4 EOL around 2026-12-31
# https://cgit.freebsd.org/src/commit/?id=3965de642c29
.if !exists(/usr/include/sys/inotify.h)
LIB_DEPENDS+=	libinotify.so:devel/libinotify
USES+=		localbase:ldflags
LDFLAGS+=	-linotify
.endif

.include <bsd.port.mk>
