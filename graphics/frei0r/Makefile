PORTNAME=	frei0r
DISTVERSIONPREFIX=	v
DISTVERSION=	${FREI0R_VERSION}
PORTREVISION?=	1
CATEGORIES=	graphics

MAINTAINER=	jhale@FreeBSD.org
COMMENT?=	Minimalistic plugin API for video effects
WWW=		https://frei0r.dyne.org/

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/LICENSES/GPL-2.0-or-later.txt

USES=		cmake compiler:c++11-lang pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	dyne

CMAKE_OFF=	BUILD_TESTING

.if defined(EXTRA_PLUGINS)
RUN_DEPENDS=	frei0r>=${FREI0R_VERSION}:graphics/frei0r
.  if ${EXTRA_PLUGINS:tl} == "cairo"
USES+=		gnome
USE_GNOME+=	cairo

CMAKE_ON+=	WITHOUT_GAVL \
		WITHOUT_OPENCV
CMAKE_OFF+=	WITHOUT_CAIRO
.  elif ${EXTRA_PLUGINS:tl} == "gavl"
LIB_DEPENDS+=	libgavl.so:multimedia/gavl

CMAKE_ON+=	WITHOUT_CAIRO \
		WITHOUT_OPENCV
CMAKE_OFF+=	WITHOUT_GAVL
.  elif ${EXTRA_PLUGINS:tl} == "opencv"
LIB_DEPENDS+=	libopencv_core.so:graphics/opencv

CMAKE_ON+=	WITHOUT_CAIRO \
		WITHOUT_GAVL
CMAKE_OFF+=	WITHOUT_OPENCV
.  endif
.else
CMAKE_ON+=	WITHOUT_CAIRO \
		WITHOUT_GAVL \
		WITHOUT_OPENCV
CMAKE_OFF+=	BUILD_EXTRA_PLUGINS
.endif

.include "version.mk"
.include <bsd.port.mk>
