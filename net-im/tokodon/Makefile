PORTNAME=	tokodon
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
CATEGORIES=	net-im kde kde-applications

MAINTAINER=	kde@FreeBSD.org
COMMENT=	KDE mastodon client
WWW=		https://apps.kde.org/tokodon/

LICENSE=	GPLv3

LIB_DEPENDS=	libKUnifiedPush.so:devel/kunifiedpush \
		libQCoro6Core.so:devel/qcoro \
		libqt6keychain.so:security/qtkeychain

USES=		cmake desktop-file-utils gettext-tools kde:6 \
		pkgconfig qt:6 tar:xz xorg
USE_KDE=	colorscheme completion config coreaddons dbusaddons \
		i18n jobwidgets kio kirigami-addons kirigami2 \
		notifications purpose qqc2-desktop-style service \
		widgetsaddons windowsystem \
		ecm:build \
		itemmodels:run kdeclarative:run sonnet:run
USE_QT=		base declarative multimedia svg websockets webview
USE_XORG=	ice sm x11 xext

.include <bsd.port.mk>
