PORTNAME=	librdkafka
DISTVERSIONPREFIX=	v
DISTVERSION=	2.16.0
CATEGORIES=	net

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Apache Kafka C/C++ library
WWW=		https://github.com/confluentinc/librdkafka/

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libcurl.so:ftp/curl \
		liblz4.so:archivers/liblz4 \
		libzstd.so:archivers/zstd

USES=		cmake:testing compiler:c11 localbase:ldflags ssl

USE_GITHUB=	yes
GH_ACCOUNT=	confluentinc

USE_LDCONFIG=	yes

CMAKE_OFF=	RDKAFKA_BUILD_TESTS

CMAKE_TESTING_ON=	RDKAFKA_BUILD_TESTS

# several tests fail, see https://github.com/confluentinc/librdkafka/issues/5663
TESTING_UNSAFE=	yes

OPTIONS_DEFINE=	SASL
OPTIONS_DEFAULT=	SHARED
OPTIONS_SINGLE=		LINKAGE
OPTIONS_SINGLE_LINKAGE=	SHARED STATIC
OPTIONS_SUB=		YES

SASL_DESC=	SASL support (tests might also benefit from)
SHARED_DESC=	Build shared libraries

SASL_LIB_DEPENDS=	libsasl2.so:security/cyrus-sasl2
SASL_CMAKE_BOOL=	WITH_SASL
STATIC_CMAKE_BOOL=	RDKAFKA_BUILD_STATIC

.include <bsd.port.mk>
