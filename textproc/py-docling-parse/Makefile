PORTNAME=	docling-parse
DISTVERSION=	7.29.0
CATEGORIES=	textproc python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	${PORTNAME:S/-/_/}-${DISTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Simple package to extract text with coordinates from programmatic PDFs
WWW=		https://github.com/docling-project/docling-parse

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pybind11>=2.13.6:devel/py-pybind11@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR} \
		cxxopts>=3.3.1:devel/cxxopts \
		loguru>=2.1.0:devel/loguru \
		nlohmann-json>=3.12.0:devel/nlohmann-json \
		utf8cpp>=4.1.1:devel/utf8cpp
LIB_DEPENDS=	libblend2d.so:graphics/blend2d \
		libfreetype.so:print/freetype2 \
		libjpeg.so:graphics/jpeg-turbo \
		liblcms2.so:graphics/lcms2 \
		libopenjp2.so:graphics/openjpeg \
		libqpdf.so:print/qpdf
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}docling-core>=2.109.0:textproc/py-docling-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pillow>=10.0.0:graphics/py-pillow@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydantic2>=2.0.0:devel/py-pydantic2@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pypdf>0:print/py-pypdf@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pypdfium2>0:graphics/py-pypdfium2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-xdist>0:devel/py-pytest-xdist@${PY_FLAVOR}

USES=		cmake:indirect python localbase pkgconfig
USE_PYTHON=	autoplist concurrent pep517 pytest

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
# performance tests need scripts/ and extra modules that are not in the sdist;
# threaded tests are very slow; the deselected tests fail with the system blend2d
# which lacks the fixes from the pinned blend2d fork that upstream bundles
TEST_ARGS=	--disable-plugin-autoload -p xdist -n 8 \
		--deselect tests/test_regression_locale_safety.py::TestFullPipelineLocaleResilience::test_all_regression_pdfs_parse_without_error \
		--deselect tests/test_unit_pdf_editor.py::test_created_fields_render_and_flatten \
		--deselect tests/test_unit_pdf_editor.py::test_flatten_form_into_page_content \
		--deselect tests/test_unit_pdf_form_appearances.py::test_combo_uses_export_value_and_displays_label \
		--deselect tests/test_unit_pdf_form_appearances.py::test_form_flatten_generates_missing_prefilled_appearance_and_retains_square \
		--deselect tests/test_unit_transparency.py::test_soft_light_blends_with_painted_background_only \
		--ignore=tests/test_unit_performance_docs.py \
		--ignore=tests/test_unit_performance_memory.py \
		--ignore=tests/test_unit_performance_report.py \
		--ignore=tests/test_unit_performance_runtime.py \
		--ignore=tests/test_unit_text_extraction_quality.py \
		--ignore=tests/test_regression_threaded_parse.py \
		--ignore=tests/test_regression_threaded_render.py \
		--deselect=tests/test_regression_pypdfium_cited_pages.py::test_cited_page_matches_pypdfium[extgstate-soft-mask] \
		--deselect=tests/test_unit_transparency.py::test_multiply_blends_with_what_is_underneath \
		--deselect=tests/test_unit_transparency.py::test_multiply_edge_colours

MAKE_ENV=	USE_SYSTEM_DEPS=ON

# tests as of 7.29.0: 1212 passed, 16 skipped

.include <bsd.port.mk>
