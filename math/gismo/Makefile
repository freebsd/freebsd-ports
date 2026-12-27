PORTNAME=	gismo
DISTVERSIONPREFIX=	v
DISTVERSION=	26.09.1
CATEGORIES=	math # geometry

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	C++ library for isogeometric analysis (IGA)
WWW=		https://gismo.github.io/ \
		https://github.com/gismo/gismo

LICENSE=	MPL20
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

USES=		cmake:testing compiler:c++14-lang
USE_GITHUB=	yes
USE_LDCONFIG=	yes

CMAKE_TESTING_ON=	GISMO_BUILD_UNITTESTS

.include <bsd.port.pre.mk>

.if ${ARCH} == aarch64
CMAKE_ARGS+=	-DTARGET_ARCHITECTURE="cortex-a53"
.elif ${ARCH} == armv6
# Raspberry Pi 1, the only supported armv6 target
CMAKE_ARGS+=	-DTARGET_ARCHITECTURE="arm1176jzf-s"
.elif ${ARCH} == armv7
CMAKE_ARGS+=	-DTARGET_ARCHITECTURE="cortex-a7"
.endif

# tests as of 26.09.1: (aarch64) 99% tests passed, 1 tests failed out of 104 (unit_gsFileManager_test), see https://github.com/gismo/gismo/issues/466

.include <bsd.port.post.mk>
