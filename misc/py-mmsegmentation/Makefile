PORTNAME=	mmsegmentation
#DISTVERSIONPREFIX=	v
DISTVERSION=	1.2.2
PORTREVISION=	6
CATEGORIES=	misc python # machine-learning
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	OpenMMLab: Semantic Segmentation Toolbox and Benchmark
WWW=		https://mmsegmentation.readthedocs.io/en/latest/

LICENSE=	APACHE20

#BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pytorch>0:misc/py-pytorch@${PY_FLAVOR}
BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}albumentations>0:graphics/py-albumentations@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}diffusers>0:misc/py-diffusers@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ftfy>0:textproc/py-ftfy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}matplotlib>=0:math/py-matplotlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mmcv>=2.0.0:misc/py-mmcv@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mmdet>0:misc/py-mmdet@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mmpretrain>0:misc/py-mmpretrain@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mmengine>=0.5.0:misc/py-mmengine@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=1.16:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>=0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}prettytable>=0:devel/py-prettytable@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}regex>=0:textproc/py-regex@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scipy>=0:science/py-scipy@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}xdoctest>=0.10.0:devel/py-xdoctest@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517 pytest

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} \
		PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKDIR=	${WRKSRC}/tests
TEST_ARGS=	--disable-plugin-autoload \
		--deselect tests/test_models/test_backbones/test_vpd.py \
		--deselect tests/test_models/test_segmentors/test_depth_estimator.py

post-build:
	@${RM} -r ${WRKSRC}/configs 2>/dev/null || ${TRUE}
	@${LN} -sf ${WRKSRC}/mmseg/.mim/configs ${WRKSRC}/configs

# tests as of 1.2.2: 134 passed, 2 skipped, 3 deselected, 2714 warnings

.include <bsd.port.mk>
