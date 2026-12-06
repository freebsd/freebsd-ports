PORTNAME=	openmsx
DISTVERSION=	22.0
CATEGORIES=	emulators
MASTER_SITES=	https://github.com/openMSX/openMSX/releases/download/RELEASE_22_0/

MAINTAINER=	dmenelkir@gmail.com
COMMENT=	Open source MSX emulator
WWW=		https://openmsx.org

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/doc/GPL.txt

LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libfreetype.so:print/freetype2 \
		libogg.so:audio/libogg \
		libpng.so:graphics/png \
		libtheoradec.so:multimedia/libtheora \
		libvorbis.so:audio/libvorbis

USES=		compiler:c++23-lang gl gmake pkgconfig python sdl tcl

USE_GL=		gl glew
USE_SDL=	sdl2 ttf2

MAKEFILE=	GNUmakefile
MAKE_ARGS=	CXXFLAGS="${CXXFLAGS}" \
		INSTALL_BINARY_DIR=${PREFIX}/bin \
		INSTALL_DOC_DIR=${DOCSDIR} \
		INSTALL_SHARE_DIR=${DATADIR} \
		OPENMSX_CXX=${CXX}

BINARY_ALIAS=	python3=${PYTHON_CMD}

OPTIONS_DEFINE=	DOCS

.include <bsd.port.pre.mk>

# build/main.mk only adds the C++23 flags when the compiler is called
# clang++ or g++; here it is called c++.
CXXFLAGS+=	-std=c++2b
.if ${CHOSEN_COMPILER_TYPE} == clang
CXXFLAGS+=	-fconstexpr-steps=2000000
.endif

.include <bsd.port.post.mk>
