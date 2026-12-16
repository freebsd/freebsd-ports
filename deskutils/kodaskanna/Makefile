PORTNAME=	kodaskanna
DISTVERSION=	0.2.4
CATEGORIES=	deskutils
MASTER_SITES=	KDE/unstable/${PORTNAME}/${DISTVERSION}/src

PATCH_SITES=	https://invent.kde.org/graphics/kodaskanna/-/commit/

MAINTAINER=	adridg@FreeBSD.org
COMMENT=	Barcode and QR-code scanner
WWW=		https://apps.kde.org/kodaskanna/

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/LICENSES/LGPL-2.1-or-later.txt

LIB_DEPENDS=	libZXing.so:textproc/zxing-cpp

USES=		cmake gettext-tools gl kde:6 pkgconfig qt:6 tar:xz xorg
USE_GL=		opengl
USE_KDE=	config configwidgets coreaddons i18n \
		kio purpose service widgetsaddons xmlgui \
		ecm:build
USE_QT=		base multimedia \
		declarative:build
USE_XORG=	x11

.include <bsd.port.mk>
