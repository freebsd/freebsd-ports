PORTNAME=	vtracer
DISTVERSION=	1.0.0
PORTREVISION=	1
CATEGORIES=	graphics python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES+=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python bindings for the Rust Vtracer raster-to-vector library
WWW=		https://www.visioncortex.org/vtracer/ \
		https://github.com/visioncortex/vtracer

LICENSE=	APACHE20 MIT
LICENSE_COMB=	dual # no license files in the sdist

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.2:devel/py-maturin@${PY_FLAVOR}

USES=		cargo python
USE_PYTHON=	pep517 autoplist concurrent

CARGO_CARGOTOML=	${WRKSRC}/vtracer-py/Cargo.toml
CARGO_BUILD=	no
CARGO_INSTALL=	no

CARGO_CRATES=	adler2-2.0.1 \
		aliasable-0.1.3 \
		autocfg-1.5.1 \
		bit-vec-0.6.3 \
		bitflags-2.13.2 \
		bytemuck-1.25.2 \
		byteorder-lite-0.1.0 \
		cfg-if-1.0.5 \
		color_quant-1.1.0 \
		crc32fast-1.5.6 \
		crunchy-0.2.4 \
		either-1.19.0 \
		fax-0.2.7 \
		fdeflate-0.3.7 \
		flate2-1.1.11 \
		flo_curves-0.3.1 \
		flo_curves-0.8.1 \
		gif-0.14.2 \
		half-2.7.1 \
		heck-0.4.1 \
		heck-0.5.0 \
		image-0.25.10 \
		image-webp-0.2.4 \
		indoc-2.0.8 \
		itertools-0.8.2 \
		itertools-0.14.0 \
		libc-0.2.191 \
		memoffset-0.9.1 \
		miniz_oxide-0.8.9 \
		miniz_oxide-0.9.1 \
		moxcms-0.8.1 \
		num-traits-0.2.19 \
		once_cell-1.21.4 \
		ouroboros-0.18.5 \
		ouroboros_macro-0.18.5 \
		png-0.18.1 \
		portable-atomic-1.15.0 \
		proc-macro2-1.0.107 \
		proc-macro2-diagnostics-0.10.1 \
		pxfm-0.1.30 \
		pyo3-0.26.0 \
		pyo3-build-config-0.26.0 \
		pyo3-ffi-0.26.0 \
		pyo3-macros-0.26.0 \
		pyo3-macros-backend-0.26.0 \
		qoi-0.4.1 \
		quick-error-2.0.1 \
		quote-1.0.47 \
		roots-0.0.6 \
		roots-0.0.8 \
		rustversion-1.0.23 \
		simd-adler32-0.3.10 \
		smallvec-1.16.6 \
		static_assertions-1.1.0 \
		syn-2.0.119 \
		target-lexicon-0.13.6 \
		tiff-0.11.3 \
		unicode-ident-1.0.27 \
		unindent-0.2.4 \
		version_check-0.9.5 \
		visioncortex-0.9.3 \
		weezl-0.1.12 \
		yansi-1.0.1 \
		zerocopy-0.8.66 \
		zerocopy-derive-0.8.66 \
		zlib-rs-0.6.9 \
		zune-core-0.5.4 \
		zune-jpeg-0.5.15

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}

do-test:
	@cd ${TEST_WRKSRC} && ${SETENV} ${TEST_ENV} ${PYTHON_CMD} ${FILESDIR}/example.py

# tests as of 1.0.0: files/example.py converts an image successfully (no upstream tests in the sdist)

.include <bsd.port.mk>
