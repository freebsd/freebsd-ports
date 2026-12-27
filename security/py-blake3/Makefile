PORTNAME=	blake3
DISTVERSION=	1.0.12
PORTREVISION=	1
CATEGORIES=	security python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python bindings for the BLAKE3 cryptographic hash function
WWW=		https://github.com/oconnor663/blake3-py

LICENSE=	APACHE20 MIT
LICENSE_COMB=	dual

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools-rust>0:devel/py-setuptools-rust@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}maturin>0:devel/py-maturin@${PY_FLAVOR}

USES=		cargo python
USE_PYTHON=	pep517 autoplist pytest

CARGO_CRATES=	arrayvec-0.7.9 \
		blake3-1.8.9 \
		cc-1.13.0 \
		cfg-if-1.0.5 \
		constant_time_eq-0.6.2 \
		cpufeatures-0.3.1 \
		crossbeam-deque-0.8.8 \
		crossbeam-epoch-0.9.21 \
		crossbeam-utils-0.8.23 \
		either-1.19.0 \
		find-msvc-tools-0.1.17 \
		heck-0.5.0 \
		hex-0.4.3 \
		libc-0.2.191 \
		memmap2-0.9.12 \
		once_cell-1.21.4 \
		portable-atomic-1.15.0 \
		proc-macro2-1.0.107 \
		pyo3-0.30.1 \
		pyo3-build-config-0.30.1 \
		pyo3-ffi-0.30.1 \
		pyo3-macros-0.30.1 \
		pyo3-macros-backend-0.30.1 \
		quote-1.0.47 \
		rayon-1.12.0 \
		rayon-core-1.13.0 \
		rustversion-1.0.23 \
		shlex-2.0.1 \
		syn-3.0.10 \
		target-lexicon-0.13.6 \
		unicode-ident-1.0.27

CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}/tests
TEST_ARGS=	--disable-plugin-autoload \
		test_blake3.py

# tests as of 1.0.12: 28 passed in 0.33s

.include <bsd.port.mk>
