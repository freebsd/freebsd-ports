PORTNAME=	qhotkey
DISTVERSION=	1.5.0-7
DISTVERSIONSUFFIX=	-gcd72a01
PORTREVISION=	2
CATEGORIES=	x11-toolkits

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Global shortcut/hotkey for Desktop Qt-Applications
WWW=		https://github.com/Skycoder42/QHotkey

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake gl qt:6 xorg
USE_QT=		base
USE_GL=		gl opengl
USE_XORG=	ice sm x11 xext
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	Skycoder42
GH_PROJECT=	QHotkey

CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_ARGS=	-DQT_DEFAULT_MAJOR_VERSION=6
CMAKE_ARGS+=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility

.include <bsd.port.mk>
