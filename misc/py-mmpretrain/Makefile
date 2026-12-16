PORTNAME=	mmpretrain
DISTVERSION=	1.2.0
CATEGORIES=	misc python # machine-learning
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	OpenMMLab: Pre-training Toolbox and Benchmark
WWW=		https://mmpretrain.readthedocs.io/en/latest/

LICENSE=	APACHE20

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pytorch>0:misc/py-pytorch@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools>0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}einops>0:misc/py-einops@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}importlib-metadata>0:devel/py-importlib-metadata@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mat4py>0:devel/py-mat4py@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}matplotlib>0:math/py-matplotlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}modelindex>0:misc/py-modelindex@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>0:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}rich>0:textproc/py-rich@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517 pytest

USE_GITHUB=	yes
GH_ACCOUNT=	open-mmlab
GH_PROJECT=	mmpretrain
GH_TAGNAME=	v${DISTVERSION}

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} \
		MPLBACKEND=Agg \
		OPENBLAS_CORETYPE=HASWELL \
		PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKDIR=	${WRKSRC}/tests
TEST_ARGS=	--disable-plugin-autoload \
		--deselect tests/test_datasets/test_datasets.py::TestMultiTaskDataset::test_parse_data_info \
		--deselect tests/test_datasets/test_transforms/test_processing.py::TestColorJitter::test_transform \
		--deselect tests/test_engine/test_hooks/test_switch_recipe_hook.py::TestSwitchRecipeHook::test_resume \
		--deselect tests/test_evaluation/test_metrics/test_retrieval.py \
		--deselect tests/test_tools.py

# tests as of 1.2.0: 622 passed, 19 deselected, 460 warnings

.include <bsd.port.mk>
