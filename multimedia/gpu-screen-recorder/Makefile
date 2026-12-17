PORTNAME=	gpu-screen-recorder
DISTVERSION=	6.2.3
CATEGORIES=	multimedia
MASTER_SITES=	https://dec05eba.com/snapshot/
DISTFILES=	${PORTNAME}.git.${DISTVERSION}.tar.gz

MAINTAINER=	kenrap@FreeBSD.org
COMMENT=	Screen recorder that has minimal impact on system performance
WWW=		https://git.dec05eba.com/gpu-screen-recorder/about

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${LOCALBASE}/include/linux/videodev2.h:multimedia/v4l_compat \
		${LOCALBASE}/include/vulkan/vulkan.h:graphics/vulkan-headers \
		${LOCALBASE}/libdata/pkgconfig/libspa-0.2.pc:multimedia/pipewire

LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg \
		libavfilter.so:multimedia/ffmpeg \
		libavformat.so:multimedia/ffmpeg \
		libavutil.so:multimedia/ffmpeg \
		libdbus-1.so:devel/dbus \
		libdrm.so:graphics/libdrm \
		libpipewire-0.3.so:multimedia/pipewire \
		libpulse.so:audio/pulseaudio \
		libswresample.so:multimedia/ffmpeg \
		libva-drm.so:multimedia/libva \
		libva.so:multimedia/libva \
		libwayland-client.so:graphics/wayland \
		libwayland-egl.so:graphics/wayland

USES=		localbase meson pkgconfig xorg
USE_XORG=	x11 xcomposite xdamage xfixes xrandr

NO_WRKSUBDIR=	yes

MESON_FALSE=	systemd capabilities nvidia_suspend_fix

.include <bsd.port.mk>
