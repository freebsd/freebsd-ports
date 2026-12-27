PORTNAME=	krdc
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
CATEGORIES=	net kde kde-applications

MAINTAINER=	kde@FreeBSD.org
COMMENT=	RDP and VNC client for KDE
WWW=		https://kde.org/applications/internet/krdc/

LIB_DEPENDS=	libvncclient.so:net/libvncserver \
		libxkbcommon.so:x11/libxkbcommon \
		libwayland-client.so:graphics/wayland \
		libwayland-cursor.so:graphics/wayland \
		libqt6keychain.so:security/qtkeychain \
		libssh.so:security/libssh

USES=		cmake compiler:c++11-lang desktop-file-utils gettext-tools gl kde:6 \
		pkgconfig qt:6 shared-mime-info tar:xz xorg
USE_GL=		opengl
USE_KDE=	bookmarks colorscheme completion config configwidgets \
		coreaddons crash dnssd guiaddons i18n iconthemes \
		jobwidgets kcmutils kio kscreen notifications notifyconfig \
		service statusnotifieritem widgetsaddons windowsystem \
		xmlgui ecm:build
USE_QT=		base \
		declarative:build
USE_XORG=	x11 xcb
USE_LDCONFIG=	yes

CMAKE_ON=	WITH_VNC

OPTIONS_DEFINE=	FREERDP DOCS SPICE
OPTIONS_DEFAULT=	FREERDP
OPTIONS_SUB=	yes

FREERDP_DESC=		Remote Desktop support via FreeRDP
FREERDP_LIB_DEPENDS=	libfreerdp3.so:net/freerdp3
FREERDP_CMAKE_BOOL=	WITH_RDP

SPICE_DESC=		Support for the SPICE protocol
SPICE_LIB_DEPENDS=	libspice-client-glib-2.0.so:deskutils/spice-gtk
SPICE_CMAKE_BOOL=	WITH_SPICE

.include <bsd.port.mk>
