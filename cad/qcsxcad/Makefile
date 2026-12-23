PORTNAME=	qcsxcad
DISTVERSIONPREFIX=	v
DISTVERSION=	0.7.0
CATEGORIES=	cad

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Qt-GUI for CSXCAD
WWW=		https://github.com/thliebig/QCSXCAD

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libCSXCAD.so:cad/csxcad \
		libfreetype.so:print/freetype2 \
		libtinyxml.so:textproc/tinyxml \
		libvtkCommonCore-${VTK_VER}.so:math/vtk${VTK_VER:R}

USES=		cmake gl pkgconfig qt:6 xorg
USE_QT=		5compat base tools:build
USE_XORG=	ice sm x11 xext xt
USE_GL=		opengl
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	thliebig
GH_PROJECT=	${PORTNAME:tu}

CMAKE_ARGS=	-DVTK_DIR=${LOCALBASE}/lib/cmake/vtk-${VTK_VER}
CMAKE_ARGS+=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility, see https://github.com/thliebig/QCSXCAD/issues/23

.include <../../math/vtk9/Makefile.version>
.include <bsd.port.mk>
