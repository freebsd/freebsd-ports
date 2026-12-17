PORTNAME=	gpu-screen-recorder-ui
DISTVERSION=	2.0.3
CATEGORIES=	multimedia
MASTER_SITES=	https://dec05eba.com/snapshot/
DISTFILES=	${PORTNAME}.git.${DISTVERSION}.tar.gz

MAINTAINER=	kenrap@FreeBSD.org
COMMENT=	Fullscreen overlay UI for GPU Screen Recorder in the style of ShadowPlay
WWW=		https://git.dec05eba.com/gpu-screen-recorder-ui/about

LICENSE=	BSD-2-Clause CC-BY-4.0 CC-BY-SA-3.0 CC0-1.0 GPL-3.0-only \
		LGPL-3.0-only MIT Unlicense
LICENSE_COMB=	multi
LICENSE_FILE_BSD-2-Clause=	${WRKSRC}/external_licenses/LICENSE-picojson
LICENSE_FILE_CC-BY-4.0=	${WRKSRC}/external_licenses/LICENSE-PS4-Buttons
LICENSE_FILE_CC-BY-SA-3.0=	${WRKSRC}/external_licenses/LICENSE-Adwaita-icon-theme
LICENSE_FILE_CC0-1.0=	${WRKSRC}/external_licenses/LICENSE-Free-Input-Prompts
LICENSE_FILE_GPL-3.0-only=	${WRKSRC}/LICENSE
LICENSE_FILE_LGPL-3.0-only=	${WRKSRC}/external_licenses/LICENSE-Adwaita-icon-theme
LICENSE_FILE_MIT=	${WRKSRC}/external_licenses/LICENSE-mgl
LICENSE_FILE_Unlicense=	${WRKSRC}/external_licenses/LICENSE-stb_image

BUILD_DEPENDS=	${LOCALBASE}/bin/wayland-scanner:graphics/wayland \
		${LOCALBASE}/include/linux/input.h:devel/evdev-proto \
		${LOCALBASE}/include/linuxapi/linux/netlink.h:devel/linuxapi

LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg \
		libavfilter.so:multimedia/ffmpeg \
		libavformat.so:multimedia/ffmpeg \
		libavutil.so:multimedia/ffmpeg \
		libdbus-1.so:devel/dbus \
		libdrm.so:graphics/libdrm \
		libfreetype.so:print/freetype2 \
		libpulse.so:audio/pulseaudio \
		libswresample.so:multimedia/ffmpeg \
		libswscale.so:multimedia/ffmpeg \
		libva.so:multimedia/libva \
		libwayland-client.so:graphics/wayland \
		libxkbcommon.so:x11/libxkbcommon

RUN_DEPENDS=	${LOCALBASE}/bin/gpu-screen-recorder:multimedia/gpu-screen-recorder

USES=		gl gnome meson pkgconfig xorg
USE_GL=		egl opengl
USE_GNOME=	glib20 pango
USE_XORG=	x11 xcomposite xcursor xext xfixes xi xrandr xrender

# Base clang does not search ${LOCALBASE}/include, so append it and the linuxapi
# shim dir after the system headers. The Linux input/netlink headers then resolve
# without ever shadowing same-named ones (limits.h, errno.h, string.h).
CFLAGS+=	-idirafter${LOCALBASE}/include \
		-idirafter${LOCALBASE}/include/linuxapi
CXXFLAGS+=	-idirafter${LOCALBASE}/include \
		-idirafter${LOCALBASE}/include/linuxapi

NO_WRKSUBDIR=	yes

# File capabilities handling is Linux-only.
MESON_FALSE=	capabilities
MESON_TRUE=	desktop-files

pre-configure:
	@${REINPLACE_CMD} -e 's|<sys/prctl\.h>|<sys/procctl.h>|g' \
		${WRKSRC}/src/LedIndicator.cpp ${WRKSRC}/src/Process.cpp \
		${WRKSRC}/src/GlobalHotkeys/GlobalHotkeysLinux.cpp

.include <bsd.port.mk>
