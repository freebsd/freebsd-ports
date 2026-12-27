PORTNAME=	streamvbyte
DISTVERSIONPREFIX=	v
DISTVERSION=	3.3.2
CATEGORIES=	archivers

MAINTAINER=	mzar@FreeBSD.org
COMMENT=	Integer compression with SIMD based on Google\'s varint
WWW=		https://github.com/fast-pack/streamvbyte

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake:testing

USE_GITHUB=	yes
GH_ACCOUNT=	fast-pack

USE_LDCONFIG=	yes

CMAKE_TESTING_ON=	STREAMVBYTE_ENABLE_TESTS

# test fails on big-endian systems
TESTING_UNSAFE=	yes

PLIST_FILES=	include/streamvbyte.h \
		include/streamvbyte_zigzag.h \
		include/streamvbytedelta.h \
		lib/libstreamvbyte.a \
		lib/libstreamvbyte.so \
		lib/libstreamvbyte.so.3 \
		lib/libstreamvbyte.so.3.3.2

.include <bsd.port.mk>
