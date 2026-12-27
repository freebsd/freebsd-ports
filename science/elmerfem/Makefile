PORTNAME=	elmerfem
DISTVERSIONPREFIX=	release-
DISTVERSION=	26.2.1
PORTREVISION=	4
CATEGORIES=	science

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Multiphysical simulation software
WWW=		https://www.elmerfem.org/blog/

LICENSE=	GPL-2.0-only

BUILD_DEPENDS=	vulkan-headers>0:graphics/vulkan-headers
LIB_DEPENDS=	libadios2_c.so:misc/adios2 \
		libcholmod.so:math/suitesparse-cholmod \
		libhdf5.so:science/hdf5 \
		libHYPRE.so:science/hypre \
		libmetis.so:math/metis \
		libmmg.so:science/mmg \
		libnetcdf.so:science/netcdf \
		libnetcdff.so:science/netcdf-fortran \
		libparpack.so:math/arpack-ng@mpich \
		libspqr.so:math/suitesparse-spqr \
	        libumfpack.so:math/suitesparse-umfpack
#LIB_DEPENDS+=	libtrilinosss.so:science/trilinos

USES=		blaslapack:openblas cmake compiler:c++11-lang fortran	\
		localbase mpi
USE_CXXSTD=	c++14
USE_GITHUB=	yes
GH_ACCOUNT=	ElmerCSC
USE_LDCONFIG=	${PREFIX}/lib/elmersolver

CMAKE_ON=	HAVE_INTTYPES_H	\
		EXTERNAL_PARPACK	\
		WITH_ADIOS2	\
		WITH_CHOLMOD	\
		WITH_ElmerIce	\
		WITH_Hypre	\
		WITH_MMG	\
		WITH_MPI	\
		WITH_NETCDF	\
		WITH_UMFPACK EXTERNAL_UMFPACK
#CMAKE_ON=	WITH_Trilinos \
		WITH_Zoltan USE_SYSTEM_ZOLTAN
CMAKE_ARGS+=	-DELMER_FEM_REVISION:STRING=${GH_TAGNAME}

ALL_TARGET=	# empty
TESTING_UNSAFE=	yes

.if !defined(MAINTAINER_MODE)
CMAKE_ARGS+=	-Wno-dev
.endif

OPTIONS_DEFINE=		DOCS GUI OCC MUMPS
OPTIONS_DEFAULT=	GUI OCC
OPTIONS_SUB=		yes

GUI_DESC=		Build with ElmerGUI (Graphical User Interface)
OCC_DESC=		Use OpenCASCADE for CAD import in ElmerGUI
MUMPS_DESC=		Use the MUMPS solver

DOCS_USES=		tex
DOCS_USE=		tex=pdftex:build

GUI_LIB_DEPENDS=	libqwt.so:x11-toolkits/qwt6
GUI_USES=		gl jpeg qt:6 xorg
GUI_USE=		gl=gl,glu xorg=ice,sm,x11,xext,xt	\
			qt=base,declarative,svg
GUI_CMAKE_BOOL=		WITH_ELMERGUI WITH_PARAVIEW WITH_QT6
GUI_CMAKE_ON=		-DQWT_LIBRARY=${QT_LIBDIR}/libqwt.so \
			-DQWT_INCLUDE_DIR=${QT_INCDIR}/qwt6 \
			-DDESIRED_QT_VERSION=6

OCC_IMPLIES=		GUI
OCC_LIB_DEPENDS=	libexpat.so:textproc/expat2 \
			libfreetype.so:print/freetype2 \
			libpng.so:graphics/png \
			libpython${_PYVERSION}.so:lang/python${PYTHON_SUFFIX} \
			libboost_thread.so:devel/boost-libs \
			libtiff.so:graphics/tiff \
			libTKernel.so:cad/opencascade \
			libvtksys-${VTK_VER}.so:math/vtk${VTK_VER:R}
OCC_USES=		python
OCC_CMAKE_BOOL=		WITH_OCC
OCC_CMAKE_ON=		-DVTK_DIR=${LOCALBASE}/lib/cmake/vtk-${VTK_VER} \
			-DPython3_EXECUTABLE=${PYTHON_CMD}

MUMPS_LIB_DEPENDS=	libcmumps.so:math/mumps \
			libparmetis.so:math/parmetis \
			libscalapack.so:math/scalapack
MUMPS_CMAKE_BOOL=	WITH_Mumps

_LIBSTAGEDIR=	${STAGEDIR}/${PREFIX}/lib/elmersolver
_PYVERSION=	${PYTHON_VER}${PYTHON_ABIVER}

SUB_FILES=	pkg-message

.include <../../math/vtk9/Makefile.version>
.include <bsd.port.pre.mk>

.if ${ARCH} == "amd64"
CFLAGS_${ARCH}=	-fPIC
CXXFLAGS_${ARCH}= -fPIC
FCFLAGS+=	-fPIC
FFLAGS+=	-fPIC
.endif

PDFS=	elmerice/Solvers/Documentation/m1qn3.pdf	\
	elmerice/Solvers/Documentation/poroussolver.pdf	\
	elmerice/Solvers/Documentation/siasolver.pdf	\
	elmerice/UserFunctions/Documentation/usf_damage.pdf	\
	fem/src/modules/contrib/ShellMultiSolver/ShellMutiSolverUserGuide.pdf

.if ${GCC_DEFAULT} >= 10
# workaround for Type mismatch between actual argument at (1) and actual argument at (2) (REAL(8)/COMPLEX(8)).
# in theory, this should set FCFLAGS, but the port does not conform
FFLAGS+=	-fallow-argument-mismatch
.endif

pre-configure:
	${RM} ${WRKSRC}/cmake/Modules/CMakeParseArguments.cmake
	${RM} -r ${WRKSRC}/elmergrid/src/metis-5.1.0
	${REINPLACE_CMD} -e 's,"metis.*/metis\.h",<metis.h>,' \
		${WRKSRC}/elmergrid/src/egparallel.c

pre-configure-DOCS-off:
	${REINPLACE_CMD} -e '/doc/s|ADD_SUB|#ADD_SUB|' ${WRKSRC}/fhutiter/CMakeLists.txt

pre-configure-OCC-on:
	${REINPLACE_CMD} -e "s|\$${VERSION}|`${PKG_QUERY} '%v' opencascade`|" \
		"${WRKSRC}/cmake/Modules/FindOCE.cmake"
	${REINPLACE_CMD} -e 's|$${INCLUDE}|${LOCALBASE}/include/OpenCASCADE|' \
		"${WRKSRC}/cmake/Modules/FindOCE.cmake"

post-install:
	${LN} -sf ElmerSolver_mpi ${STAGEDIR}${PREFIX}/bin/ElmerSolver
	${LN} -sf libelmersolver.so ${_LIBSTAGEDIR}/libelmersolver.so.0
	${LN} -sf libfhuti.so ${_LIBSTAGEDIR}/libfhuti.so.0
	${LN} -sf libmatc.so ${_LIBSTAGEDIR}/libmatc.so.0
	${INSTALL_LIB} ${BUILD_WRKSRC}/fem/src/libmpi_stubs.so	\
		${_LIBSTAGEDIR}/
	${LN} -sf libmpi_stubs.so ${_LIBSTAGEDIR}/libmpi_stubs.so.0
	@${STRIP_CMD} ${STAGEDIR}/${PREFIX}/bin/ElmerGrid

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PDFS:C|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

do-test:
	@cd ${TEST_WRKSRC} && ctest -C ${CMAKE_BUILD_TYPE} ${_MAKE_JOBS}

.include <bsd.port.post.mk>
