PORTNAME=	NBlood
DISTVERSION=	r14397
CATEGORIES=	games

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Reverse-engineered ports of Build games using EDuke32 engine
WWW=		https://github.com/NBlood/NBlood

LICENSE=	GPLv2 BUILDLIC
LICENSE_COMB=	multi
LICENSE_NAME_BUILDLIC=	BUILD SOURCE CODE LICENSE
LICENSE_FILE_BUILDLIC=	${WRKSRC}/source/build/buildlic.txt
LICENSE_FILE_GPLv2=	${WRKSRC}/source/duke3d/gpl-2.0.txt
LICENSE_PERMS_BUILDLIC=	dist-mirror pkg-mirror auto-accept

LIB_DEPENDS=	libFLAC.so:audio/flac

USES=		compiler:c++14-lang gmake sdl
USE_GITHUB=	yes
USE_SDL=	sdl2

MAKEFILE=	GNUmakefile
MAKE_ARGS=	CC=${CC} CXX=${CXX} CLANG=1 PRETTY_OUTPUT=0 USE_MIMALLOC=0
PLIST_FILES=	bin/pcexhumed \
		bin/nblood \
		bin/rednukem

OPTIONS_DEFINE=		GTK2 VPX
OPTIONS_DEFAULT=	VPX

GTK2_USES=		gnome pkgconfig
GTK2_USE=		GNOME=gdkpixbufextra:build,gtk20
GTK2_MAKE_ARGS_OFF=	HAVE_GTK2=0
VPX_LIB_DEPENDS=	libvpx.so:multimedia/libvpx
VPX_MAKE_ARGS_OFF=	USE_LIBVPX=0

.include <bsd.port.options.mk>

.if ${ARCH} == i386
BUILD_DEPENDS+=	nasm:devel/nasm
.elif ${ARCH} == riscv64
MAKE_ARGS+=	LTO=0
.endif

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/pcexhumed ${STAGEDIR}${PREFIX}/bin
	${INSTALL_PROGRAM} ${WRKSRC}/nblood ${STAGEDIR}${PREFIX}/bin
	${INSTALL_PROGRAM} ${WRKSRC}/rednukem ${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
