PORTNAME=	onnx
DISTVERSION=	1.24.0
CATEGORIES=	misc # machine-learning
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Open Neural Network eXchange
WWW=		https://onnx.ai \
		https://github.com/onnx/onnx

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		cmake:devel/cmake-core \
		protoc-gen-mypy:devel/py-mypy-protobuf@${PY_FLAVOR} \
		protoc:devel/protobuf \
		${PYTHON_PKGNAMEPREFIX}nanobind>0:devel/py-nanobind@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}protobuf>=6.31.1:devel/py-protobuf@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scikit-build-core>0:devel/py-scikit-build-core@${PY_FLAVOR}
LIB_DEPENDS=	libprotobuf-lite.so:devel/protobuf
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}ml-dtypes>=0.5.4:math/py-ml-dtypes@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=1.26:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}protobuf>=6.31.1:devel/py-protobuf@${PY_FLAVOR}
OPT_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pillow>=12.2.0:graphics/py-pillow@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}parameterized>0:devel/py-parameterized@${PY_FLAVOR}

USES=		compiler:c++17-lang cpe python shebangfix
USE_PYTHON=	pep517 concurrent autoplist pytest

CPE_VENDOR=	linuxfoundation

CXXFLAGS+=	-Dstat64=stat
MAKE_ENV+=	CMAKE_ARGS="-DProtobuf_PROTOC_EXECUTABLE=${LOCALBASE}/bin/protoc -DONNX_USE_PROTOBUF_SHARED_LIBS=ON"

SHEBANG_FILES=	onnx/gen_proto.py

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}/tests/python
TEST_ARGS=	--disable-plugin-autoload \
		--ignore=${WRKSRC}/tests/python/onnx_sphinx_test.py

BINARY_ALIAS=	python=${PYTHON_CMD}

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}/onnx/onnx_cpp2py_export*.so

# tests as of 1.24.0: 15931 passed, 4642 skipped, 18 xfailed, 52 warnings in 55.13s (torch tests need LD_STATIC_TLS_EXTRA=4096)

.include <bsd.port.mk>
