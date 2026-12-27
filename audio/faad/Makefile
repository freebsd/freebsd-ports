PORTNAME=	faad2
DISTVERSION=	2.12.0
PORTEPOCH=	1
CATEGORIES=	audio

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	MPEG-2 and MPEG-4 AAC audio decoder (shim for FAAD3)
WWW=		https://github.com/FreewareAdvancedAudio/faad2

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libfaad3.so:audio/faac

USES=		cmake:testing cpe
CPE_VENDOR=	faad2_project
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	FreewareAdvancedAudio

CMAKE_TESTING_ON=	FAAD_BUILD_TESTS

PLIST_SUB=	SOVERSION=${DISTVERSION}

.include <bsd.port.mk>
