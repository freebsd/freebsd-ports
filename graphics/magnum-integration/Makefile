PORTNAME=	magnum-integration
DISTVERSIONPREFIX=	v
DISTVERSION=	2020.06-435
DISTVERSIONSUFFIX=	-g915a1af0
PORTREVISION=	1
CATEGORIES=	graphics

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Magnum Graphics: Integration libraries
WWW=		https://magnum.graphics/ \
		https://github.com/mosra/magnum-integration

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	glm>0:math/glm
LIB_DEPENDS=	libassimp.so:multimedia/assimp \
		libLinearMath.so:devel/bullet \
		libccd.so:math/libccd \
		libCorradePluginManager.so:devel/corrade \
		libdart.so:misc/dartsim \
		libfcl.so:math/fcl \
		libglfw.so:graphics/glfw \
		libfmt.so:devel/libfmt \
		libimgui.so:x11-toolkits/imgui \
		libMagnum.so:graphics/magnum \
		liboctomap.so:math/octomap

USES=		cmake compiler:c++14-lang gl
USE_GL=		opengl
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	mosra
GH_TUPLE=	mosra:toolchains:fa282e8:t/toolchains

CMAKE_ARGS=	-DLIB_SUFFIX:STRING=""

CMAKE_ON=	MAGNUM_WITH_BULLET \
		MAGNUM_WITH_EIGEN \
		MAGNUM_WITH_GLM \
		MAGNUM_WITH_DART \
		MAGNUM_WITH_IMGUI

.include <bsd.port.mk>
