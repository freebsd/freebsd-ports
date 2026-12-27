PORTNAME=	cairo-dock
DISTVERSION=	3.7.0
CATEGORIES=	deskutils

MAINTAINER=	laurent@FreeBSD.org
COMMENT=	Lightweight and eye-candy dock (program launcher)
WWW=		https://github.com/Cairo-Dock/cairo-dock-core/wiki/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libcurl.so:ftp/curl \
		libgio-2.0.so:devel/glib20 \
		libgthread-2.0.so:devel/glib20 \
		libharfbuzz.so:print/harfbuzz \
		libsecret-1.so:security/libsecret
RUN_DEPENDS=	bash:shells/bash \
		compiz:x11-wm/compiz \
		sox:audio/sox

USES=		cmake desktop-file-utils gettext-tools gl gnome \
		localbase:ldflags libarchive pkgconfig shebangfix
USE_GITHUB=	yes
GH_ACCOUNT=	Cairo-Dock
GH_PROJECT=	${PORTNAME}-core
USE_GL=		glu
USE_GNOME=	cairo glib20 gtk30 librsvg2 libxml2
USE_LDCONFIG=	yes
SHEBANG_FILES=	data/scripts/cairo-dock-package-theme.sh \
		data/scripts/help_scripts.sh data/scripts/initial-setup.sh

# __BSD_VISIBLE needed for sendfile(2) in cairo-dock-file-manager.c
CFLAGS+=	-D__BSD_VISIBLE
LDFLAGS+=	-lm

OPTIONS_DEFINE=		WAYLAND X11
OPTIONS_DEFAULT=	EGL WAYLAND X11
OPTIONS_RADIO=		GL
OPTIONS_RADIO_GL=	EGL GLX

EGL_DESC=	${GLX_DESC:S/X11/Native/}

EGL_USE=		GL=egl
EGL_CMAKE_BOOL=		enable-egl-support
GLX_IMPLIES=		X11
GLX_USE=		GL=gl
WAYLAND_IMPLIES=	EGL
WAYLAND_CATEGORIES=	wayland
WAYLAND_BUILD_DEPENDS=	${LOCALBASE}/share/ECM/cmake/ECMConfig.cmake:devel/kf6-extra-cmake-modules \
			${LOCALBASE}/include/linux/input.h:devel/evdev-proto
WAYLAND_LIB_DEPENDS=	libevdev.so:devel/libevdev \
			libgtk-layer-shell.so:x11-toolkits/gtk-layer-shell \
			libjson-c.so:devel/json-c \
			libwayland-client.so:graphics/wayland
WAYLAND_USE=		GL=egl
WAYLAND_CMAKE_BOOL=	enable-wayland-support
X11_USES=		xorg
X11_USE=		XORG=x11,xcomposite,xinerama,xrandr,xrender,xtst,xxf86vm
X11_CMAKE_BOOL=		enable-x11-support

post-patch:
	@${FIND} ${WRKSRC}/src ${WRKSRC}/data -type f \
		! -name '*.orig' ! -name '*.bak' ! -name '*.rej' \
		-exec ${GREP} -IqE '/usr/share/(applications|icons|pixmaps)|/usr/bin/cairo-dock' {} \; \
		-exec ${REINPLACE_CMD} -E \
			-e 's|/usr/bin/cairo-dock|${PREFIX}/bin/cairo-dock|g' \
			-e 's|/usr/share/applications/cairo-dock\.desktop|${PREFIX}/share/applications/cairo-dock.desktop|g' \
			-e 's|/usr/share/pixmaps/cairo-dock\.svg|${PREFIX}/share/pixmaps/cairo-dock.svg|g' \
			-e 's@/usr/share/(applications|icons|pixmaps)@${LOCALBASE}/share/\1@g' \
			{} +

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libgldi.so

.include <bsd.port.mk>
