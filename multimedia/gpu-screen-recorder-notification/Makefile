PORTNAME=	gpu-screen-recorder-notification
DISTVERSION=	1.3.12
CATEGORIES=	multimedia
MASTER_SITES=	https://dec05eba.com/snapshot/
DISTFILES=	${PORTNAME}.git.${DISTVERSION}.tar.gz

MAINTAINER=	kenrap@FreeBSD.org
COMMENT=	ShadowPlay-style notification popups for GPU Screen Recorder
WWW=		https://git.dec05eba.com/gpu-screen-recorder-notification/about

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${LOCALBASE}/bin/wayland-scanner:graphics/wayland \
		${LOCALBASE}/include/linux/input.h:devel/evdev-proto

LIB_DEPENDS=	libfreetype.so:print/freetype2 \
		libwayland-client.so:graphics/wayland \
		libxkbcommon.so:x11/libxkbcommon

# The project's bundled mgl library dlopens libGL, libGLX, and libEGL at
# runtime instead of linking them, all provided by graphics/libglvnd.
RUN_DEPENDS=	${LOCALBASE}/lib/libEGL.so:graphics/libglvnd

USES=		gnome localbase meson pkgconfig xorg
USE_GNOME=	glib20 pango
USE_XORG=	x11 xext xrandr xrender

NO_WRKSUBDIR=	yes

PLIST_FILES=	bin/gsr-notify \
		share/gsr-notify/images/record.png \
		share/gsr-notify/images/replay.png \
		share/gsr-notify/images/screenshot.png \
		share/gsr-notify/images/stream.png \
		share/gsr-notify/shaders/squircle.frag

.include <bsd.port.mk>
