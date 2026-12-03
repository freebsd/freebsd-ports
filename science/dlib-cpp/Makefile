PORTNAME=	dlib
DISTVERSIONPREFIX=v
DISTVERSION=	20.0.1
CATEGORIES=	science devel math
PKGNAMESUFFIX=	-cpp

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Machine learning framework written in C++
WWW=		http://dlib.net

LICENSE=	BSL-1.0
LICENSE_FILE=	${WRKSRC}/dlib/LICENSE.txt

LIB_DEPENDS=	libpng.so:graphics/png \
		libgif.so:graphics/giflib

USES=			cmake compiler:c++11-lang cpe jpeg pkgconfig sqlite tar:bzip2
USE_LDCONFIG=		yes

USE_GITHUB=		yes
GH_ACCOUNT=		davisking

EXTRACT_AFTER_ARGS=	--exclude=${PORTNAME}-${DISTVERSION}/dlib/external \
			--no-same-owner --no-same-permissions

CMAKE_ON=		BUILD_SHARED_LIBS

OPTIONS_DEFINE=		BLASLAPACK FFMPEG X11
OPTIONS_DEFAULT=	X11

BLASLAPACK_DESC=	Use OpenBLAS for matrix operations
FFMPEG_DESC=		Build with the FFMPEG wrappers

BLASLAPACK_USES=	blaslapack:openblas
BLASLAPACK_CMAKE_OFF=	-DDLIB_USE_BLAS=0 -DDLIB_USE_LAPACK=0
FFMPEG_LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg

X11_USES=		xorg
X11_USE=		XORG=ice,sm,x11,xext
X11_CMAKE_BOOL_OFF=	DLIB_NO_GUI_SUPPORT

.include <bsd.port.mk>
