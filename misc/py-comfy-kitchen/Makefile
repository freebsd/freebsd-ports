PORTNAME=	comfy-kitchen
DISTVERSIONPREFIX=	v
DISTVERSION=	0.2.43
CATEGORIES=	misc python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	ComfyUI: Fast kernel library for Diffusion inference
WWW=		https://github.com/Comfy-Org/comfy-kitchen

LICENSE=	APACHE20

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}nanobind>=2.0.0:devel/py-nanobind@${PY_FLAVOR} \
		${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
BUILD_DEPENDS+=	cmake:devel/cmake
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pytorch>=2.5.0:misc/py-pytorch@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

USE_GITHUB=	yes
GH_ACCOUNT=	Comfy-Org

NO_ARCH=	yes # it would have binaries when CUDA would be enabled

# CUDA is not available on FreeBSD
MAKE_ENV+=	COMFY_KITCHEN_NO_CUDA=1

# importing torch fails with 'No space available for static Thread Local Storage' unless libc10 is preloaded
TEST_ENV+=	LD_PRELOAD=${PYTHON_SITELIBDIR}/torch/lib/libc10.so

# HIP/CUDA build-configuration tests are not applicable on FreeBSD
TEST_ARGS=	--disable-plugin-autoload -p no:black -p no:ruff -p no:mypy \
		--ignore=${WRKSRC}/tests/test_hip_dispatch.py

do-test:
	@cd ${WRKSRC} && ${SETENV} ${TEST_ENV} ${PYTHON_CMD} -m pytest -v -rs \
		${TEST_ARGS}

# tests as of 0.2.43: 791 passed, 4768 skipped, 2 warnings

.include <bsd.port.mk>
