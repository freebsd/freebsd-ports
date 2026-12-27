PORTNAME=	ZeenkoVNA
DISTVERSIONPREFIX=	v
DISTVERSION=	1.2.3
PORTREVISION=	1
CATEGORIES=	comms

MAINTAINER=	mr@FreeBSD.org
COMMENT=	Native Qt 6 desktop application for vector network analysers
WWW=		https://github.com/hugen79/ZeenkoVNA

LICENSE=	GPLv3

LIB_DEPENDS=	libQt6SerialPort.so:comms/qt6-serialport

USES=		cmake compiler:c++20-lang pkgconfig qt:6
USE_QT=		base svg tools
#USE_GL=		opengl

USE_GITHUB=	yes
GH_ACCOUNT=	hugen79
GH_PROJECT=	ZeenkoVNA

.include <bsd.port.mk>
