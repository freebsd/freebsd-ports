PORTNAME=	print-manager
DISTVERSION=	${KDE_PLASMA_VERSION}
CATEGORIES=	print kde kde-plasma6lts

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Printer manager for KDE
WWW=		https://www.kde.org

LIB_DEPENDS=	libcups.so:print/cups

USES=		cmake compiler:c++11-lang cpe gettext kde:6 pkgconfig qt:6 tar:xz \
		xorg
USE_KDE=	config configwidgets coreaddons dbusaddons i18n \
		kio kirigami2 kcmutils libplasma \
		notifications widgetsaddons windowsystem \
		ecm:build
USE_QT=		base declarative
USE_XORG=	x11
CPE_VENDOR=	kde
CPE_PRODUCT=	plasma

post-patch:
	${REINPLACE_CMD} '/CUPS_DATADIR/s|/usr/share/cups|${LOCALBASE}/share/cups|' \
               ${PATCH_WRKSRC}/src/libkcups/KCupsRequest.cpp

.include <bsd.port.mk>
