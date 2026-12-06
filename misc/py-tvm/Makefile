PORTNAME=	tvm
DISTVERSIONPREFIX=	v
DISTVERSION=	0.27.0
CATEGORIES=	misc # machine-learning
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Deep learning compiler stack for cpu, gpu and specialized accelerators
WWW=		https://tvm.ai/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}scikit-build-core>=0.11:devel/py-scikit-build-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>=8:devel/py-setuptools-scm@${PY_FLAVOR}
LIB_DEPENDS=	libtvm_compiler.so:misc/tvm \
		libtvm_runtime.so:misc/tvm
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}apache-tvm-ffi>=0.1.14:misc/py-apache-tvm-ffi@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}cloudpickle>0:devel/py-cloudpickle@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ml-dtypes>0:math/py-ml-dtypes@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}psutil>0:sysutils/py-psutil@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scipy>0:science/py-scipy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tornado>0:www/py-tornado@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}typing-extensions>0:devel/py-typing-extensions@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 concurrent pytest # autoplist fails; tests fail, see https://github.com/apache/tvm/issues/13132

USE_GITHUB=	yes
GH_ACCOUNT=	apache
GH_PROJECT=	tvm

LLVM_VERSION=	${LLVM_DEFAULT} # same as in misc/tvm
RUN_DEPENDS+=	llvm-config${LLVM_VERSION}:devel/llvm${LLVM_VERSION}

# only the Python package: the libraries come from misc/tvm
MAKE_ENV+=	SETUPTOOLS_SCM_PRETEND_VERSION=${DISTVERSION} \
		SKBUILD_WHEEL_CMAKE=false
# the wheel is named after the apache-tvm project
PEP517_INSTALL_CMD=	${PYTHON_CMD} -m installer --destdir ${STAGEDIR} \
			${PYTHON_DISABLE_BYTECODE:D--no-compile-bytecode} --prefix ${PREFIX} \
			${BUILD_WRKSRC}/dist/apache_tvm-${DISTVERSION}*.whl
TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}

BINARY_ALIAS=	git=false

post-patch:
	# mlc-z3-static is only needed for the C++ build, which misc/tvm does
	@${REINPLACE_CMD} -e '/"mlc-z3-static/d' ${WRKSRC}/pyproject.toml
	@${REINPLACE_CMD} -e 's|%%LOCALBASE%%|${LOCALBASE}|' ${WRKSRC}/python/tvm/libinfo.py
	@${RM} ${WRKSRC}/pyproject.toml.bak ${WRKSRC}/python/tvm/libinfo.py.bak
	# stale module that can't be imported, removed upstream in c89ebf33e2
	@${RM} ${WRKSRC}/python/tvm/ir/type_relation.py

do-install: # USES=python's do-install expects a tvm-*.dist-info
	@${MKDIR} ${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
	@cd ${INSTALL_WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${PEP517_INSTALL_CMD}

post-install:
	# autoplist because python's autoplist expects a tvm-*.dist-info, and the wheel is apache_tvm
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} ${PYTHON_SITELIBDIR:C|${LOCALBASE}/||} -type f -or -type l > ${TMPPLIST}

# Not clear from docs how to run Python tests, see https://github.com/apache/tvm/issues/12158

.include <bsd.port.mk>
