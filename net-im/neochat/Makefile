PORTNAME=	neochat
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
CATEGORIES=	net-im deskutils kde kde-applications

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Glossy Matrix IM client based on KDE technologies
WWW=		https://invent.kde.org/network/neochat

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSES/GPL-3.0-only.txt

BUILD_DEPENDS=	kquickimageeditor-qt6>=0.2.0:graphics/kquickimageeditor
LIB_DEPENDS=	libKUnifiedPush.so:devel/kunifiedpush \
		libQCoro6Core.so:devel/qcoro \
		libQuotientQt6.so:net-im/libquotient \
		libcmark.so:textproc/cmark \
		libqt6keychain.so:security/qtkeychain \
		libolm.so:security/olm \
		libKirigamiActionCollection.so:x11-toolkits/kirigami-app-components
RUN_DEPENDS=	kquickimageeditor-qt6>=0.2.0:graphics/kquickimageeditor

USES=		cmake compiler:c++20-lang desktop-file-utils gettext-tools kde:6 \
		pkgconfig qt:6 tar:xz xorg
USE_KDE=	colorscheme completion config coreaddons crash \
		dbusaddons i18n itemmodels jobwidgets kio kirigami-addons \
		kirigami2 notifications purpose qqc2-desktop-style \
		service syntaxhighlighting \
		widgetsaddons windowsystem \
		kquickcharts:run prison:run \
		ecm:build
USE_QT=		base declarative multimedia speech svg webview \
		location:run positioning:run
USE_XORG=	x11

.include <bsd.port.mk>
