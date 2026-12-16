PORTNAME=	dxx-rebirth
DISTVERSION=	20261214
CATEGORIES=	games

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Open source port of Descent and Descent 2
WWW=		https://www.dxx-rebirth.com/

LICENSE=	GPLv3 PARALLAX
LICENSE_COMB=	multi
LICENSE_NAME_PARALLAX=	original Parallax license
LICENSE_FILE_GPLv3=	${WRKSRC}/GPL-3.txt
LICENSE_FILE_PARALLAX=	${WRKSRC}/COPYING.txt
LICENSE_PERMS_PARALLAX=	dist-mirror pkg-mirror auto-accept

LIB_DEPENDS=	libphysfs.so:devel/physfs \
		libpng.so:graphics/png

USES=		gl localbase:ldflags pkgconfig scons sdl
USE_GCC=	yes
USE_GITHUB=	yes
GH_TAGNAME=	5bdea2b
USE_GL=		gl glu
USE_SDL=	image2 mixer2 sdl2

MAKE_ARGS+=	d1x_sharepath=${DATADIR}/d1x \
		d2x_sharepath=${DATADIR}/d2x \
		ignore_unknown_variables=1 \
		prefix=${PREFIX} \
		sdl2=1 \
		verbosebuild=1 \
		--install-sandbox=${STAGEDIR}

PLIST_FILES=	bin/d1x-rebirth \
		bin/d2x-rebirth

.include <bsd.port.options.mk>

.if ${ARCH} != riscv64
MAKE_ARGS+=	lto=${MAKE_JOBS_NUMBER}
.endif

# scons keeps its signatures in build/.sconsign only if build/ exists when
# it starts, otherwise the stage phase rebuilds everything
pre-build:
	@${MKDIR} ${WRKSRC}/build

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/d1x-rebirth \
		${STAGEDIR}${PREFIX}/bin/d2x-rebirth

.include <bsd.port.mk>
