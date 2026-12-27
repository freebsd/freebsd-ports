PORTNAME=	libmongocrypt
DISTVERSION=	1.21.2
PORTREVISION=	1
CATEGORIES=	databases

MAINTAINER=	hiroo@FreeBSD.org
COMMENT=	MongoDB companion C library for client side encryption in drivers
WWW=		https://github.com/mongodb/libmongocrypt

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libbson2.so:devel/libbson \
		libmongoc2.so:devel/mongo-c-driver

USES=		cmake cpe python:build ssl

CPE_VENDOR=	${GH_ACCOUNT}

USE_GITHUB=	yes
GH_ACCOUNT=	mongodb

USE_LDCONFIG=	yes

CMAKE_ARGS=	-DBUILD_VERSION=${DISTVERSION} \
		-DMONGOCRYPT_CRYPTO=OpenSSL \
		-DMONGOCRYPT_MONGOC_DIR="USE-SYSTEM"
CMAKE_ON=	USE_SHARED_LIBBSON
CMAKE_OFF=	BUILD_TESTING ENABLE_ONLINE_TESTS \
		MONGOCRYPT_ENABLE_DECIMAL128

PORTSCOUT=	limit:^[0-9\.]*$$

.include <bsd.port.mk>
