PORTNAME=	libspecbleach
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.2
CATEGORIES=	audio

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	C library for audio noise reduction
WWW=		https://github.com/lucianodato/libspecbleach

LICENSE=	LGPL21
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake:testing pkgconfig
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	lucianodato

CMAKE_ON=	SPECBLEACH_BUILD_EXTRAS
CMAKE_TESTING_ON=	ENABLE_TESTS

PLIST_FILES=	include/specbleach.hpp \
		include/specbleach_denoiser.h \
		include/specbleach_export.h \
		include/specbleach_stereo.h \
		include/specbleach_stereo.hpp \
		include/specbleach_version.h \
		lib/libspecbleach.so \
		lib/libspecbleach.so.0 \
		lib/libspecbleach.so.0.4.1 \
		lib/libspecbleach_extras.so \
		lib/libspecbleach_extras.so.0 \
		lib/libspecbleach_extras.so.0.4.1 \
		libdata/pkgconfig/specbleach.pc \
		libdata/pkgconfig/specbleach-extras.pc \
		lib/cmake/libspecbleach/libspecbleachConfig.cmake \
		lib/cmake/libspecbleach/libspecbleachConfigVersion.cmake \
		lib/cmake/libspecbleach/libspecbleachExtrasTargets-release.cmake \
		lib/cmake/libspecbleach/libspecbleachExtrasTargets.cmake \
		lib/cmake/libspecbleach/libspecbleachTargets-release.cmake \
		lib/cmake/libspecbleach/libspecbleachTargets.cmake

# tests as of 0.4.2: 100% tests passed, 0 tests failed out of 43

.include <bsd.port.mk>
