PORTNAME=	metis
DISTVERSIONPREFIX=	v
DISTVERSION=	5.2.1
PORTEPOCH=	1
CATEGORIES=	math

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Package for unstructured graph partitioning
WWW=		https://bitbucket.org/petsc/pkg-metis

LICENSE=	Apache-2.0

LIB_DEPENDS=	libGKlib.so:devel/gklib

# Keep cmake:insource to be used by math/parmetis
USES=		cmake:insource,noninja compiler:c11 tar:bzip2

USE_GITHUB=	yes
GH_ACCOUNT=	KarypisLab
GH_PROJECT=	${PORTNAME:tu}

SHLIB_MAJOR?=	2

OPTIONS_DEFINE=		OPENMP
OPTIONS_DEFINE_amd64=	LONGINDEX
OPTIONS_DEFINE_aarch64=	LONGINDEX
OPTIONS_DEFINE_powerpc64=LONGINDEX
OPTIONS_DEFINE_powerpc64le=LONGINDEX
OPTIONS_DEFINE_riscv64=	LONGINDEX
OPTIONS_DEFAULT_amd64=	OPENMP
OPTIONS_DEFAULT_i386=	OPENMP
OPTIONS_DEFAULT_powerpc64=	OPENMP
OPTIONS_DEFAULT_powerpc64le=	OPENMP
OPTIONS_SUB=		yes

LONGINDEX_DESC=	set indexes to 64 bits
OPENMP_DESC=	multithreading via OpenMP

OPENMP_CMAKE_BOOL=	OPENMP

USE_LDCONFIG=yes

CMAKE_ON=	SHARED METIS_INSTALL
CMAKE_ARGS=	-DSHLIB_MAJOR:STRING="${SHLIB_MAJOR}"
ALL_TARGET=	all

CFLAGS+=	-I${WRKSRC}/include -fpic

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MLONGINDEX}
CFLAGS+=	-DIDXTYPEWIDTH=64 -DREALTYPEWIDTH=64
.else
CFLAGS+=	-DIDXTYPEWIDTH=32 -DREALTYPEWIDTH=32
.endif

pre-configure-LONGINDEX-on:
	${REINPLACE_CMD} -e 's|//#define |#define |;s|WIDTH 32|WIDTH 64|' \
		${WRKSRC}/include/metis.h

pre-configure-LONGINDEX-off:
	${REINPLACE_CMD} -e 's|//#define |#define |' \
		${WRKSRC}/include/metis.h

.if defined(MAINTAINER_MODE)
# No more graph directory, to be taken from an original tarball
# e.g. https://people.freebsd.org/~thierry/metis-5.1.0.tar.gz
test: build
	cd ${WRKSRC}/graphs ; ../programs/gpmetis ./4elt.graph 5
.endif

.include <bsd.port.mk>
