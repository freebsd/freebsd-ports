PORTNAME=	goatools
DISTVERSIONPREFIX=	v
DISTVERSION=	1.6.9
CATEGORIES=	biology python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	patrick@crandol.com
COMMENT=	Tools for processing and visualizing Gene Ontology terms
WWW=		https://github.com/tanghaibao/goatools/

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>0:devel/py-setuptools-scm@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYNUMPY} \
		${PYTHON_PKGNAMEPREFIX}ftpretty>0:ftp/py-ftpretty@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}openpyxl>0:textproc/py-openpyxl@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pandas>0:math/py-pandas@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydot>0:graphics/py-pydot@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}requests>0:www/py-requests@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}rich>0:textproc/py-rich@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scipy>0:science/py-scipy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools>0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}statsmodels>0:math/py-statsmodels@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}xlsxwriter>0:textproc/py-xlsxwriter@${PY_FLAVOR}

USES=		python
# Not MASTER_SITES=PYPI: the PyPI sdist has no test suite
# https://github.com/tanghaibao/goatools/issues/362
USE_GITHUB=	yes
GH_ACCOUNT=	tanghaibao
USE_PYTHON=	autoplist concurrent pep517 pytest

MAKE_ENV=	SETUPTOOLS_SCM_PRETEND_VERSION=${DISTVERSION}

# Only the test files that pass without network access; the rest of upstream's
# suite, and the other tests of test_goea_local.py, download go-basic.obo and
# annotation files from the Internet.
TEST_ARGS=	tests/test_combine_nt_lists.py \
		tests/test_david_nts.py \
		tests/test_dict_items_indexing.py \
		tests/test_fold_enrichment.py \
		tests/test_get_paths.py \
		tests/test_get_unique_fields.py \
		tests/test_go_draw.py \
		tests/test_go_name_shorten.py \
		tests/test_goea_elim.py \
		tests/test_goea_local.py::test_unknown_gos \
		tests/test_goea_statsmodels.py \
		tests/test_gosearch_fields.py \
		tests/test_gpad_versions.py \
		tests/test_i145_blank_goids.py \
		tests/test_i339_silent_init.py \
		tests/test_i92_relationship_parentchild.py \
		tests/test_id_mismatch_errors.py \
		tests/test_multiple_testing.py \
		tests/test_obographs.py \
		tests/test_parents_ancestors.py \
		tests/test_write_hier.py

NO_ARCH=	yes

.include <bsd.port.mk>
