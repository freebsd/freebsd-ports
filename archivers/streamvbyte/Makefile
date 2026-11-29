PORTNAME=	streamvbyte
DISTVERSIONPREFIX=	v
DISTVERSION=	3.2.1
CATEGORIES=	archivers

MAINTAINER=	mzar@FreeBSD.org
COMMENT=	Integer compression with SIMD based on Google\'s varint
WWW=		https://github.com/fast-pack/streamvbyte

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USE_GITHUB=	yes
GH_ACCOUNT=	fast-pack

USES=		cmake:testing

# For vbz-compression using static lib
CMAKE_ARGS+=	-DCMAKE_POSITION_INDEPENDENT_CODE=ON

CMAKE_TESTING_ON=	STREAMVBYTE_ENABLE_TESTS

# test fails on big-endian systems
TESTING_UNSAFE=	yes

PLIST_FILES=	include/streamvbyte.h \
		include/streamvbyte_zigzag.h \
		include/streamvbytedelta.h \
		lib/libstreamvbyte.a

.include <bsd.port.mk>
