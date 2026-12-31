PORTNAME=	metaeuk
DISTVERSION=	7
DISTVERSIONSUFFIX=	-bba0d80
CATEGORIES=	biology

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Gene discovery and annotation for large-scale eukaryotic metagenomics
WWW=		https://github.com/soedinglab/metaeuk

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENCE.md

NOT_FOR_ARCHS=	armv6 armv7 i386 powerpc # 32-bit platforms produce wrong results based on https://github.com/soedinglab/metaeuk/issues/85#issuecomment-1888379107
NOT_FOR_ARCHS+=	powerpc64 # many modules produce wrong results on big-endian architectures

BUILD_DEPENDS=	xxd:sysutils/xxd
TEST_DEPENDS=	bash:shells/bash

USES=		cmake perl5 shebangfix
USE_PERL5=	build

USE_GITHUB=	yes
GH_ACCOUNT=	soedinglab
GH_TUPLE=	soedinglab:metaeuk-regression:f7c3999:metaeuk_regression/tests \
		soedinglab:MMseqs2-Regression:5e3bc17:MMseqs2_Regression/lib/mmseqs/util/regression

SHEBANG_GLOB=	*.sh

PLIST_FILES=	bin/metaeuk

CMAKE_OFF=	NATIVE_ARCH
CMAKE_ARGS=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility, see https://github.com/soedinglab/metaeuk/issues/99

.include <bsd.port.options.mk>

.if !exists(/usr/include/omp.h) # https://github.com/soedinglab/metaeuk/issues/85
CMAKE_ARGS+=	-DREQUIRE_OPENMP:BOOL=OFF

post-patch: # workaround for https://github.com/soedinglab/metaeuk/issues/55
	@${REINPLACE_CMD} -e 's|set(REQUIRE_OPENMP 1 |set(REQUIRE_OPENMP 0 |' ${WRKSRC}/lib/mmseqs/src/CMakeLists.txt
.endif

do-test:
	@cd ${WRKSRC}/tests && ./run.sh ${STAGEDIR}${PREFIX}/bin/metaeuk

.include <bsd.port.mk>
