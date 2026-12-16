PORTNAME=	g810-led
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.3
CATEGORIES=	misc

MAINTAINER=	avereeken@fastmail.de
COMMENT=	LED controller for Logitech G-series keyboards
WWW=		https://github.com/MatMoul/g810-led

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	hidapi>0:comms/hidapi
LIB_DEPENDS=	libhidapi.so:comms/hidapi

USES=		cpe gmake
USE_GCC=	yes
CPE_VENDOR=	g810-led_project

USE_GITHUB=	yes
GH_ACCOUNT=	MatMoul

MAKEFILE=	makefile

.include <bsd.port.mk>
