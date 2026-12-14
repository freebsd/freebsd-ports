PORTNAME=	gpaw
DISTVERSION=	26.11.0
CATEGORIES=	science python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	DFT and beyond within the projector-augmented wave method in chemistry
WWW=		https://wiki.fysik.dtu.dk/gpaw/ \
		https://gitlab.com/gpaw/gpaw

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>=1.20:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pybind11>=2.6.2:devel/py-pybind11@${PY_FLAVOR}
LIB_DEPENDS=	libblas.so:math/blas \
		libmpich.so:net/mpich \
		libopenblas.so:math/openblas \
		libxc.so:science/libxc
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}ase>=3.29.0:science/py-ase@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}matplotlib>0:math/py-matplotlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=1.20:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scipy>=1.6.0:science/py-scipy@${PY_FLAVOR} \
		gpaw-setups>0:science/gpaw-setups

USES=		gettext-runtime localbase python
USE_PYTHON=	distutils concurrent autoplist

LDFLAGS+=	-lmpi # otherwise: ImportError: /usr/local/lib/python3.8/site-packages/_gpaw.cpython-38.so: Undefined symbol "MPI_Comm_rank"

post-patch:
	@${RM} -rf ${WRKSRC}/doc

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}/_gpaw*.so

do-test: install
	@cd ${WRKDIR} && ${SETENV} GPAW_SETUP_PATH=${LOCALBASE}/share/gpaw-setups gpaw test # also runs the 2-CPU MPI test

# tests as of 26.11.0: `gpaw test` passed (1-CPU and 2-CPU MPI test calculations)

.include <bsd.port.mk>
