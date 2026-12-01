PORTNAME=	qFlipper
PORTVERSION=	1.3.3
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	kbowling@FreeBSD.org
COMMENT=	Application for updating Flipper Zero firmware
WWW=		https://github.com/flipperdevices/qFlipper

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libprotobuf-nanopb.so:devel/nanopb

USES=		compiler:c++17-lang desktop-file-utils gl qmake qt:6

USE_GITHUB=	yes
GH_ACCOUNT=	flipperdevices
USE_GL=		opengl
USE_QT=		5compat base declarative serialport svg tools:build

QMAKE_ARGS=	QT_PLUGINDIR="${QT_PLUGINDIR}"

CFLAGS+=	-I${LOCALBASE}/include/nanopb

PLIST_FILES=	bin/qFlipper \
		bin/qFlipper-cli \
		${QT_PLUGINDIR_REL}/libflipperproto0.so \
		share/applications/qFlipper.desktop \
		share/icons/hicolor/512x512/apps/qFlipper.png

.include <bsd.port.mk>
