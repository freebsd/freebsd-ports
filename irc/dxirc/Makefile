PORTNAME=	dxirc
PORTVERSION=	1.50.0
CATEGORIES=	irc
MASTER_SITES=	SF/${PORTNAME}/${PORTVERSION}

MAINTAINER=	archdvx@dxsolutions.org
COMMENT=	Simple IRC client
WWW=		https://www.dxirc.org/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cmake compiler:c++17-lang localbase:ldflags pkgconfig

CMAKE_OFF=	DXIRC_BUILD_TESTS

OPTIONS_DEFINE=		ENCHANT LUA NLS NOTIFY
OPTIONS_MULTI=		GUI
OPTIONS_MULTI_GUI=	FOX16 QT6
OPTIONS_DEFAULT=	LUA NOTIFY QT6
OPTIONS_SUB=		yes

ENCHANT_DESC=		Spell checking support via Enchant
ENCHANT_LIB_DEPENDS=	libenchant-2.so:textproc/enchant2
ENCHANT_CMAKE_BOOL=	USE_ENCHANT

FOX16_DESC=		FOX 1.6 toolkit GUI
FOX16_LIB_DEPENDS=	libdbus-1.so:devel/dbus \
			libfontconfig.so:x11-fonts/fontconfig \
			libFOX-1.6.so:x11-toolkits/fox16
FOX16_USES=		ssl xorg
FOX16_USE=		XORG=x11,xft
FOX16_CMAKE_BOOL=	BUILD_FOX
FOX16_CMAKE_ON=		-DFOX_ENABLE_IPV6:BOOL=ON

LUA_USES=		lua
LUA_CMAKE_BOOL_OFF=	CMAKE_DISABLE_FIND_PACKAGE_Lua

NLS_USES=		gettext
NLS_CMAKE_BOOL_OFF=	CMAKE_DISABLE_FIND_PACKAGE_Gettext \
			CMAKE_DISABLE_FIND_PACKAGE_Libintl

NOTIFY_DESC=		Desktop notifications via notify-send
NOTIFY_RUN_DEPENDS=	notify-send:devel/libnotify

QT6_DESC=		Qt 6 toolkit GUI
QT6_USES=		gl qt:6
QT6_USE=		GL=opengl QT=base,multimedia
QT6_CMAKE_BOOL=		BUILD_QT QT6

.include <bsd.port.mk>
