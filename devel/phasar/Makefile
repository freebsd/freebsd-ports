PORTNAME=	phasar
DISTVERSIONPREFIX=	v
DISTVERSION=	2610
PORTREVISION=	2
CATEGORIES=	devel science

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	LLVM-based static analysis framework
WWW=		https://phasar.org \
		https://github.com/secure-software-engineering/phasar

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

LIB_DEPENDS=	libboost_graph.so:devel/boost-libs \
		libcurl.so:ftp/curl \
		libroaring.so:devel/croaring \
		libzstd.so:archivers/zstd
RUN_DEPENDS=	bash:shells/bash
TEST_DEPENDS=	googletest>0:devel/googletest

USES=		cmake:testing llvm:build,lib,min=20,max=20 localbase:ldflags python shebangfix sqlite compiler:c++20-lang
USE_LDCONFIG=	yes

SHEBANG_GLOB=	*.py *.sh

PLIST_SUB=	SOVERSION=${PORTVERSION}

CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	PHASAR_BUILD_UNITTESTS
CMAKE_TESTING_ON=	PHASAR_BUILD_UNITTESTS
CMAKE_TESTING_TARGET=	all

CMAKE_ARGS+=	-DLLVM_DIR=${LOCALBASE}/llvm20/lib/cmake/llvm -DPHASAR_LLVM_VERSION=20.1

USE_GITHUB=	yes
GH_ACCOUNT=	secure-software-engineering
GH_TUPLE=	nlohmann:json:55f9368:json/external/json \
		pboettch:json-schema-validator:349cba9:json_schema_validator/external/json-schema-validator

CONFLICTS_INSTALL=nlohmann-json # see https://github.com/secure-software-engineering/phasar/issues/715

post-install: # workaround for https://github.com/secure-software-engineering/phasar/issues/566
	@${RM} -r \
		${STAGEDIR}${PREFIX}/include/gtest \
		${STAGEDIR}${PREFIX}/include/nlohmann

.include <bsd.port.mk>
