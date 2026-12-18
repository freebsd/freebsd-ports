PORTNAME=	pymadness
DISTVERSION=	2026.12.14 # upstream didn't make any releases for 11 years but keep making commits, so use the date for now (other distros do the same)
CATEGORIES=	science python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python bindings for MADNESS multiresolution library
WWW=		https://github.com/m-a-d-n-e-s-s/madness

LICENSE=	GPLv2
LICENSE_FILE=	${WRKDIR}/${GH_PROJECT}-${GH_TAGNAME}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}scikit-build-core>=0.5:devel/py-scikit-build-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pybind11>=2.11:devel/py-pybind11@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>0:math/py-numpy@${PY_FLAVOR} \
		cmake>0:devel/cmake \
		nlohmann-json>0:devel/nlohmann-json \
		libsysinfo>0:devel/libsysinfo
LIB_DEPENDS=	libblas.so:math/blas \
		liblapack.so:math/lapack \
		libmctc-lib.so:science/mctc-lib \
		libmpi.so:net/mpich \
		libs-dftd3.so:science/simple-dftd3 \
		libxc.so:science/libxc
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>0:math/py-numpy@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pytest>0:devel/py-pytest@${PY_FLAVOR}

USES=		compiler:c++20-lang fortran localbase:ldflags python
USE_PYTHON=	pep517 pytest
USE_GITHUB=	yes
GH_ACCOUNT=	m-a-d-n-e-s-s
GH_PROJECT=	madness
GH_TAGNAME=	024b0b0457d20244e26f5b09aad0025544ff15fa

# scikit-build-core invokes CMake from src/pymadness with ../.. as source dir
WRKSRC_SUBDIR=	src/pymadness
PATCH_WRKSRC=	${WRKDIR}/${GH_PROJECT}-${GH_TAGNAME}

# Disable network fetches and build static libs to avoid the shared-library
# spinlock initialization issue seen in science/madness.
# BUILD_TESTING is disabled during packaging; do-test enables it for the subset.
PEP517_BUILD_CONFIG_SETTING=	-Ccmake.args=-DENABLE_PYTHON=ON \
				-Ccmake.args=-DENABLE_LIBXSMM=OFF \
				-Ccmake.args=-DBUILD_SHARED_LIBS=OFF \
				-Ccmake.args=-DBUILD_TESTING=OFF \
				-Ccmake.args=-DMADNESS_BUILD_LIBRARIES_ONLY=ON \
				-Ccmake.args=-DMPI_C_COMPILER=${LOCALBASE}/bin/mpicc \
				-Ccmake.args=-DMPI_CXX_COMPILER=${LOCALBASE}/bin/mpicxx \
				-Ccmake.args=-DMPI_Fortran_COMPILER=${LOCALBASE}/bin/mpif90 \
				-Ccmake.args=-DMADNESS_INSTALL_LIBDIR=. \
				-Ccmake.args=-DLAPACK_LIBRARIES='-L${LOCALBASE}/lib -llapack -lblas -L${LOCALBASE}/lib/gcc${GCC_DEFAULT} -lgcc_s'

# The sdist version comes from pyproject.toml (0.1.0); align it with DISTVERSION
# so the PEP-517 installer can locate the wheel.
post-patch:
	@${REINPLACE_CMD} -e 's/^version = "0\.1\.0"/version = "${DISTVERSION}"/' ${WRKSRC}/pyproject.toml
	@${RM} -f ${WRKSRC}/src/pymadness/__init__.py.orig

.for arch in armv6 armv7 i386 powerpc powerpcspe
BROKEN_${arch}=	compilation fails: error: constexpr variable 'range_size' must be initialized by a constant expression (constexpr std::uint64_t range_size = 1ul<<32;)
.endfor

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}/tests
TEST_ARGS=	--disable-plugin-autoload

# tests as of 2026.12.14: 43 passed in 143.19s (0:02:23)

.include <bsd.port.mk>
