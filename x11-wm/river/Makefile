PORTNAME=	river
DISTVERSIONPREFIX=	v
DISTVERSION=	0.5.2
CATEGORIES=	x11-wm wayland

MAINTAINER=	siva@FreeBSD.org
COMMENT=	Non-monolithic Wayland compositor
WWW=		https://isaacfreund.com/software/river/

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSES/GPL-3.0-only.txt

BUILD_DEPENDS=	evdev-proto>0:devel/evdev-proto \
		wayland-protocols>0:graphics/wayland-protocols
LIB_DEPENDS=	libevdev.so:devel/libevdev \
		libwayland-server.so:graphics/wayland \
		libwlroots-0.20.so:x11-toolkits/wlroots020 \
		libinput.so:x11/libinput \
		libxkbcommon.so:x11/libxkbcommon

USE_FORGEJO=	yes

USES=		pkgconfig xorg zig
USE_XORG=	pixman

OPTIONS_DEFINE=	MANPAGES X11
OPTIONS_DEFAULT=MANPAGES X11
OPTIONS_SUB=	yes

MANPAGES_BUILD_DEPENDS=	scdoc:textproc/scdoc
MANPAGES_CONFIGURE_ON=	-Dman-pages=true
MANPAGES_CONFIGURE_OFF=	-Dman-pages=false

X11_CONFIGURE_ON=	-Dxwayland=true
X11_CONFIGURE_OFF=	-Dxwayland=false

do-test:
	@(cd ${BUILD_WRKSRC} && ${SETENVI} ${WRK_ENV} ${ZIG_ENV} ${ZIG_CMD} build test ${ZIG_ARGS})

.include <bsd.port.mk>
