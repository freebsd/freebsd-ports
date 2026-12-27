PORTNAME=	elisa
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
CATEGORIES=	audio kde kde-applications

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Audio player with QML and KDE Plasma integration
WWW=		https://userbase.kde.org/Elisa

LICENSE=	LGPL3+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libDragonMediaBackend.so:multimedia/dragon-media-backend

USES=		cmake compiler:c++14-lang desktop-file-utils gettext-tools kde:6 \
		pkgconfig qt:6 tar:xz xorg
USE_KDE=	bookmarks codecs completion config configwidgets \
		coreaddons crash dbusaddons filemetadata i18n iconthemes \
		itemviews jobwidgets kio kirigami-addons \
		kirigami2 qqc2-desktop-style service solid \
		widgetsaddons xmlgui \
		ecm:build
USE_QT=		base multimedia
USE_XORG=	x11

.include <bsd.port.mk>
