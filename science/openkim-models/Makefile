PORTNAME=	openkim-models
DISTVERSION=	2021-08-11
PORTREVISION=	3
CATEGORIES=	science
MASTER_SITES=	https://s3.openkim.org/archives/collection/

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Open Knowledgebase of Interatomic Models
WWW=		https://openkim.org/

LICENSE=	CDDL
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	xxd:sysutils/xxd
LIB_DEPENDS=	libkim-api.so:science/kim-api

USES=		cmake:noninja compiler:c++11-lang fortran tar:txz

CMAKE_ARGS=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility

post-configure:
	@cd ${CONFIGURE_WRKSRC}/model-drivers/DUNN__MD_292677547454_000/eigen-v3.3.7/Eigen/src/Core/arch/AltiVec && \
		${REINPLACE_CMD} 's/\([ (]\)_BIG_ENDIAN/\1__BIG_ENDIAN__/' \
		Complex.h MathFunctions.h PacketMath.h
	@cd ${CONFIGURE_WRKSRC}/model-drivers/hNN__MD_435082866799_001/eigen-v3.3.7/Eigen/src/Core/arch/AltiVec && \
		${REINPLACE_CMD} 's/\([ (]\)_BIG_ENDIAN/\1__BIG_ENDIAN__/' \
		Complex.h MathFunctions.h PacketMath.h

.include <bsd.port.mk>
