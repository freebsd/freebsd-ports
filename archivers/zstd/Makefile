PORTNAME=	zstd
PORTVERSION=	1.6.0
PORTREVISION=	1
CATEGORIES=	archivers
MASTER_SITES=	https://github.com/meta/zstd/releases/download/v${PORTVERSION}/

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Fast real-time compression algorithm
WWW=		https://meta.github.io/zstd/ \
		https://github.com/meta/zstd

LICENSE=	BSD3CLAUSE GPLv2
LICENSE_COMB=	dual
LICENSE_FILE_BSD3CLAUSE=${WRKSRC}/LICENSE
LICENSE_FILE_GPLv2=	${WRKSRC}/COPYING

USES=		cpe gmake localbase:ldflags tar:zst

ALL_TARGET=	default
BINARY_ALIAS=	gmd5sum=md5sum
CFLAGS+=	-fPIC
MAKE_ENV=	INSTALL_DATA="${INSTALL_DATA}" \
		INSTALL_MAN="${INSTALL_MAN}" \
		INSTALL_PROGRAM="${INSTALL_PROGRAM}" \
		INSTALL_SCRIPT="${INSTALL_SCRIPT}" \
		V=1
TEST_TARGET=	check
USE_LDCONFIG=	yes

PLIST_SUB=	BUILD_TYPE=${BUILD_TYPE:tl} \
		PORTVERSION=${PORTVERSION}
SUB_FILES=	zstdConfigVersion.cmake \
		zstdTargets_shared-BUILD_TYPE.cmake \
		zstdTargets_static-BUILD_TYPE.cmake
SUB_LIST=	BUILD_TYPE=${BUILD_TYPE} \
		BUILD_TYPE_CAPS=${BUILD_TYPE:tu} \
		PORTVERSION=${PORTVERSION}

CPE_VENDOR=	facebook
CPE_PRODUCT=	zstandard

BUILD_TYPE=	${defined(WITH_DEBUG) :?Debug:Release}

OPTIONS_DEFINE=	LEGACY LZ4 OPTIMIZED_CFLAGS
OPTIONS_DEFAULT=LZ4 OPTIMIZED_CFLAGS
LEGACY_DESC=	Decoding of legacy v0.5-v0.7 formats

LEGACY_MAKE_ARGS=	ZSTD_LEGACY_SUPPORT=5
LEGACY_MAKE_ARGS_OFF=	ZSTD_LEGACY_SUPPORT=0
LZ4_LIB_DEPENDS=	liblz4.so:archivers/liblz4
LZ4_MAKE_ARGS=		HAVE_LZ4=1
LZ4_MAKE_ARGS_OFF=	HAVE_LZ4=0
OPTIMIZED_CFLAGS_VARS=	CFLAGS+=-O3

post-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/lib/cmake/zstd
	${MV} ${WRKDIR}/zstdTargets_shared-BUILD_TYPE.cmake ${WRKDIR}/zstdTargets_shared-${BUILD_TYPE:tl}.cmake
	${MV} ${WRKDIR}/zstdTargets_static-BUILD_TYPE.cmake ${WRKDIR}/zstdTargets_static-${BUILD_TYPE:tl}.cmake
	${INSTALL_DATA} ${FILESDIR}/*.cmake ${WRKDIR}/*.cmake ${STAGEDIR}${PREFIX}/lib/cmake/zstd/
	${LN} -s zstd.1.gz ${STAGEDIR}${PREFIX}/share/man/man1/zstdmt.1.gz

.include <bsd.port.mk>
