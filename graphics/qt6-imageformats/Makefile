PORTNAME=	imageformats
DISTVERSION=	${QT6_VERSION}
PORTREVISION=	1
CATEGORIES=	graphics
PKGNAMEPREFIX=	qt6-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Qt6 plugins for additional image formats: TIFF, MNG, TGA, WBMP

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}cyclonedx-python-lib>0:textproc/py-cyclonedx-python-lib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}spdx-tools>=0.8.3:misc/py-spdx-tools@${PY_FLAVOR} \
		vulkan-headers>=1.4:graphics/vulkan-headers

USES=		cmake compiler:c++17-lang cpe gl jpeg pkgconfig python:build \
		qt-dist:6
CPE_PRODUCT=	qt
USE_GL=		opengl
USE_LDCONFIG=	${PREFIX}/${QT_LIBDIR_REL}
USE_QT=		base

OPTIONS_DEFINE=		JASPER LIBMNG TIFF WEBP
OPTIONS_DEFAULT=	JASPER TIFF WEBP
OPTIONS_SUB=		yes

JASPER_LIB_DEPENDS=	libjasper.so:graphics/jasper
JASPER_CMAKE_BOOL=	FEATURE_jasper

LIBMNG_LIB_DEPENDS=	libmng.so:graphics/libmng
LIBMNG_CMAKE_BOOL=		FEATURE_mng

TIFF_LIB_DEPENDS=	libtiff.so:graphics/tiff
TIFF_CMAKE_BOOL=	FEATURE_tiff

WEBP_LIB_DEPENDS=	libwebp.so:graphics/webp
WEBP_CMAKE_BOOL=	FEATURE_webp

.include <bsd.port.mk>
