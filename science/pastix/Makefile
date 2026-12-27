PORTNAME=	pastix
PORTVERSION=	6.5.0
CATEGORIES=	science
MASTER_SITES=	https://gitlab.inria.fr/api/v4/projects/987/packages/generic/pastix/${PORTVERSION}/

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	PaStiX: a sparse direct solver
WWW=		https://solverstack.gitlabpages.inria.fr/pastix/

LICENSE=	LGPL-3.0-only

LIB_DEPENDS=	libhwloc.so:devel/hwloc2\
		libjulia.so:lang/julia	\
		libmetis.so:math/metis	\
		libscotch.so:cad/scotch
BUILD_RUN_DEPENDS=	\
		bash:shells/bash	\
		${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR}

USES=		cmake blaslapack:openblas fortran pkgconfig python

#USE_GITLAB=	yes
#GL_SITE=	https://gitlab.inria.fr/
#GL_ACCOUNT=	solverstack
#GL_PROJECT=	pastix spm:s morse_cmake:m
#GL_TAGNAME=	6e35c2ba179013b058f5d4e1afd4b451953149c6	\
#		14e36c1586c9ba13f938b1a89f51c080d6551392:s	\
#		31cd2bbb0d76f2b9fd83011d8f079d97540b0ba8:m
#GL_SUBDIR=	spm:s cmake_modules/morse_cmake:m

CMAKE_ON=	BUILD_SHARED_LIBS	\
		PASTIX_ORDERING_METIS
CMAKE_OFF=	PASTIX_INT64	# Scotch is not built with int64
CMAKE_ARGS=	-DPython_VERSION_MAJOR=${PYTHON_MAJOR_VER}	\
		-DPython_VERSION_MINOR=${PYTHON_VER:E}
LDFLAGS+=	-lm
USE_LDCONFIG=	yes
TEST_TARGET=	test

PLIST_SUB=	VER=${PORTVERSION} VE=${PORTVERSION:R} SPMVE=1.3

OPTIONS_DEFINE=	EXAMPLES
EX2FIX=		spm/examples spm/wrappers/fortran90 spm/wrappers/python
EX2FIX2=	example example/old wrappers/julia wrappers/fortran90 wrappers/python

pre-configure:
.for ex in ${EX2FIX}
	${REINPLACE_CMD} -e 's|DESTINATION examples|DESTINATION ${EXAMPLESDIR}/${ex:C/examples//:C/example//}|'	\
			-e 's|share/doc/spm/examples|${EXAMPLESDIR}/spm|'	\
		${WRKSRC}/${ex}/CMakeLists.txt
.endfor
.for ex in ${EX2FIX2}
	${REINPLACE_CMD} -e 's|share/doc/pastix/examples|share/examples/pastix|' \
		${WRKSRC}/${ex}/CMakeLists.txt
.endfor

.include <bsd.port.mk>
