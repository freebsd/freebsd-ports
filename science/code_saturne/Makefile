PORTNAME=	code_saturne
PORTVERSION=	9.2.0	# Devel channel
DISTVERSIONPREFIX=	v
CATEGORIES=	science parallel

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	EDF's general purpose Computational Fluid Dynamics (CFD) software
WWW=		https://www.code-saturne.org/

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${MPI4PY}	\
		gsed:textproc/gsed	\
		${PYTHON_PKGNAMEPREFIX}pyside6-tools>0:devel/pyside6-tools@${PY_FLAVOR}
LIB_DEPENDS=	libcgns.so:science/cgnslib \
		libhdf5.so:science/hdf5	 \
		libHYPRE.so:science/hypre \
		libpetsc.so:science/PETSc \
		libsmumps.so:math/mumps \
		libmedC.so:french/med \
		libmedcoupling.so:science/medcoupling \
		libscalapack.so:math/scalapack \
		libscotch.so:cad/scotch	\
		libsuperlu.so:math/superlu \
		libsysinfo.so:devel/libsysinfo
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}matplotlib>0:math/py-matplotlib@${PY_FLAVOR}	\
		${MPI4PY}	\
		xmgrace:math/grace	\
		bash:shells/bash	\
		xterm:x11/xterm

USES=		autoreconf bison blaslapack:openblas compiler:c11 fortran gettext	\
		gnome gmake iconv localbase libtool mpi:mpich pyqt:6 python shebangfix	\
		xorg

USE_GITHUB=	yes
GH_ACCOUNT=	code-saturne

USE_GNOME=	libxml2
USE_PYQT=	pyqt6
USE_XORG=	x11
SHEBANG_FILES=	install_saturne.py tests/unittests.py build-aux/*.py
CFLAGS+=	-D__XSI_VISIBLE
CPPFLAGS+=	-I${LOCALBASE}/include -I${LOCALBASE}/include/libxml2	\
		-Wno-error=incompatible-function-pointer-types		\
		-Wno-incompatible-function-pointer-types -Wno-implicit-int
GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--without-salome --without-salome-yacs --without-salome-kernel	\
		--without-salome-gui --enable-python	\
		--with-blas=${LOCALBASE} --with-blas-type=BLAS	\
		--with-blas-include=${LOCALBASE}/include	\
		--with-blas-lib=${LOCALBASE}/lib	\
		--with-blas-libs=${BLASLIB}	\
		--with-hypre="${LOCALBASE}" --with-mpi	\
		--with-mumps="${LOCALBASE}" --with-petsc="${LOCALBASE}"	\
		--with-scotch-include="${LOCALBASE}/include"
CONFIGURE_ENV=	ac_cv_path_SED=${LOCALBASE}/bin/gsed
LIBS=		-lsysinfo
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
MAKE_ENV=	PYTHONDONTWRITEBYTECODE=1

USE_LDCONFIG=	yes
INSTALL_TARGET=	install-strip
BINARY_ALIAS=	python=${PYTHON_CMD}	\
		pyuic=pyuic6 rcc=${LOCALBASE}/PySide6/bin/rcc

OPTIONS_DEFINE=		DOCS
OPTIONS_DEFAULT=	METIS
OPTIONS_RADIO=		METIS
OPTIONS_RADIO_METIS=	METIS PARMETIS
OPTIONS_SUB=		yes
METIS_DESC=		Support of METIS
METIS_LIB_DEPENDS=	libmetis.so:math/metis
METIS_CONFIGURE_ON=	--with-metis-include="${LOCALBASE}/include"
PARMETIS_DESC=		Support of ParMETIS
PARMETIS_LIB_DEPENDS=	libparmetis.so:math/parmetis
PARMETIS_CONFIGURE_ON=	--with-metis-include="${LOCALBASE}/include/parmetis"	\
			--with-metis-lib="${LOCALBASE}/lib"
PARMETIS_CONFIGURE_ENV=	LIBS=-lexecinfo

TEST_TARGET=	check

.if defined(PACKAGE_BUILDING)
TERM=		vt100	# Force for pointyhat to override su
.else
TERM?=		vt100	# Default value needed for tput in jail or tinderbox
.endif

.include <bsd.port.options.mk>

.if ${ARCH} == "i386"
# /wrkdirs/usr/ports/science/code_saturne/work/code_saturne-5.3.0/src/apps/.libs
# /libsaturne.so:
# undefined reference to `__atomic_compare_exchange'
CONFIGURE_ARGS+=	--disable-openmp
.else
CONFIGURE_ARGS+=	--enable-openmp
.endif

.if ${PORT_OPTIONS:MDOCS}
USES+=		tex
USE_TEX=	tex:build
BUILD_DEPENDS+=	fig2dev:print/fig2dev		\
		doxygen:devel/doxygen		\
		dot:graphics/graphviz		\
		dvips:print/tex-dvipsk		\
		${PYTHON_PKGNAMEPREFIX}pyside6>0:devel/pyside6@${PY_FLAVOR}	\
		${PYTHON_PKGNAMEPREFIX}sphinx>=0,1:textproc/py-sphinx@${PY_FLAVOR}
BINARY_ALIAS+=	sphinx-build=sphinx-build-${PYTHON_VER}
ALL_TARGET=	all pdf
DOCS=		AUTHORS ChangeLog README
PORTDOCS=	*
.endif

pre-configure:
	${REINPLACE_CMD} -e 's|/usr/bin/env python|${PYTHON_CMD}|'	\
		${WRKSRC}/Makefile.am
.for cs in config/cs_auto_flags.sh libple/config/ple_auto_flags.sh
	${REINPLACE_CMD} -e 's|fopenmp=libomp|fopenmp|' ${WRKSRC}/${cs}
.endfor

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/libexec/code_saturne/cs_solver
	(cd ${STAGEDIR}${PREFIX} && PYTHONDONTWRITEBYTECODE=1	\
		${PYTHON_CMD} ${PYTHON_LIBDIR}/compileall.py	\
		-d ${PREFIX} -f ${PYTHONPREFIX_SITELIBDIR:S,${PREFIX}/,,})
	${SED} -i '' -e 's|${STAGEDIR}/||'	\
		${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}/code_saturne/install_files.txt

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${DOCS:C|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
