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

BUILD_DEPENDS=	as:devel/binutils
LIB_DEPENDS=	libphysfs.so:devel/physfs \
		libpng.so:graphics/png

USES=		gl localbase:ldflags pkgconfig scons sdl tar:xz
USE_GCC=	yes
USE_GITHUB=	yes
GH_TAGNAME=	5bdea2b
USE_GL=		gl glu
USE_SDL=	image2 mixer2 sdl2

MAKE_ARGS+=	d1x_sharepath=${DATADIR}/d1x \
		d2x_sharepath=${DATADIR}/d2x \
		ignore_unknown_variables=1 \
		ipv6=yes \
		prefix=${PREFIX} \
		sdl2=1 \
		use_tracker=yes \
		use_udp=yes \
		verbosebuild=1 \
		--install-sandbox=${STAGEDIR} \
		-j${MAKE_JOBS_NUMBER}

PLIST_FILES=	bin/d1x-rebirth \
		bin/d2x-rebirth

.include <bsd.port.options.mk>

.if ${ARCH} != riscv64
MAKE_ARGS+=	lto=1
.endif

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/d1x-rebirth \
		${STAGEDIR}${PREFIX}/bin/d2x-rebirth

.include <bsd.port.mk>
