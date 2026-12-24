PORTNAME=	hdf5
PORTVERSION=	2.3.1
CATEGORIES=	science archivers graphics
PKGNAMESUFFIX=	-23

MAINTAINER=	wen@FreeBSD.org
COMMENT=	Hierarchical Data Format library (from NCSA) 2.3
WWW=		https://www.hdfgroup.org/HDF5/

LICENSE=	BSD4CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

OPTIONS_DEFINE=		FORTRAN SZIP
OPTIONS_RADIO=		SUPPORT
OPTIONS_RADIO_SUPPORT=	CXX PARALLEL
OPTIONS_DEFAULT=	CXX FORTRAN SZIP
OPTIONS_SUB=		yes

USES=		cmake:testing cpe localbase perl5 pkgconfig tar:bzip2
CPE_VENDOR=	hdfgroup
TEST_TARGET=	test
USE_LDCONFIG=	yes
PORTSUFF=	${PORTNAME}${PKGNAMESUFFIX}
CMAKE_ARGS=	-DHDF5_LIB_INFIX:STRING="-23"
EXAMPLESDIR=	${PREFIX}/share/examples/${PORTSUFF}

USE_GITHUB=	yes
GH_ACCOUNT=	HDFGroup

SUFF2FIX=	c++/src/h5c++.in fortran/src/h5fc.in

CXX_CMAKE_BOOL=	HDF5_BUILD_CPP_LIB

FORTRAN_USES=		fortran
FORTRAN_CMAKE_BOOL=	HDF5_BUILD_FORTRAN
FORTRAN__VARS=		FCFLAGS_f90="${FCFLAGS}" LIBS="-lstdc++"

PARALLEL_DESC=		Parallel support
PARALLEL_IMPLIES=	FORTRAN
PARALLEL_CMAKE_BOOL=	HDF5_ENABLE_PARALLEL
PARALLEL_USES=		localbase:ldflags mpi:mpich
PARALLEL_VARS=		FCFLAGS+=-I${LOCALBASE}/include

SZIP_CMAKE_BOOL=	HDF5_ENABLE_SZIP_SUPPORT
SZIP_LIB_DEPENDS=	libsz.so:science/libaec

post-stage:
	cd ${STAGEDIR}${PREFIX}/bin && ( \
		for f in `${FIND} . -type f`; do \
			${MV} $$f $${f}-23; \
		done; \
	)
	${MKDIR} ${STAGEDIR}${PREFIX}/include/hdf5-23
	${MV} ${STAGEDIR}${PREFIX}/include/*.h	\
		${STAGEDIR}${PREFIX}/include/hdf5-23/
	@${MKDIR} ${STAGEDIR}${DATADIR}-23 ${STAGEDIR}${PREFIX}/lib/cmake/hdf5-23
	${MV} ${STAGEDIR}${PREFIX}/lib/cmake/hdf5/* ${STAGEDIR}${PREFIX}/lib/cmake/hdf5-23
	${RM} -r ${STAGEDIR}${PREFIX}/lib/cmake/hdf5 ${STAGEDIR}${DATADIR}-23	\
		${STAGEDIR}${PREFIX}/share/doc/HDF5
	${RM} ${STAGEDIR}${PREFIX}/share/LICENSE

post-stage-FORTRAN-on:
.for ext in mod
	${MV} ${STAGEDIR}${PREFIX}/include/*.${ext}	\
		${STAGEDIR}${PREFIX}/include/hdf5-23/
.endfor
	${MV} ${STAGEDIR}${PREFIX}/include/mod/* ${STAGEDIR}${PREFIX}/include/hdf5-23/
	${RMDIR} ${STAGEDIR}${PREFIX}/include/mod

.include <bsd.port.mk>
