PORTNAME=	kscreenlocker
DISTVERSION=	${KDE_PLASMA_VERSION}
PORTREVISION=	1
CATEGORIES=	security kde kde-plasma6lts

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Library and components for secure lock screen architecture

BUILD_DEPENDS=	ck-list-sessions:sysutils/consolekit2
LIB_DEPENDS=	libwayland-client.so:graphics/wayland \
		libxcb-keysyms.so:x11/xcb-util-keysyms \
		libxkbcommon.so:x11/libxkbcommon
RUN_DEPENDS=	ck-list-sessions:sysutils/consolekit2 \
		dbus-send:devel/dbus \
		unix-selfauth-helper>=1.0:security/unix-selfauth-helper

USES=		cmake cpe gettext-tools gl kde:6 pkgconfig qt:6 tar:xz xorg
USE_GL=		opengl
USE_KDE=	crash globalaccel i18n idletime kcmutils kio \
		notifications solid svg windowsystem xmlgui \
		ecm:build
# KDE Plasma
USE_KDE+=	layer-shell-qt libkscreen libplasma
USE_QT=		base declarative \
		tools:build
USE_XORG=	x11 xcb xext xi
CPE_VENDOR=	kde

SUB_FILES=	kde.pam

post-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/etc/pam.d
	${INSTALL_DATA} ${WRKDIR}/kde.pam ${STAGEDIR}${PREFIX}/etc/pam.d/kde

.include <bsd.port.mk>
