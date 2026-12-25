PORTNAME=	frostwork
DISTVERSION=	0.2.2
CATEGORIES=	textproc python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	skreuzer@FreeBSD.org
COMMENT=	Streaming HTML extraction with CSS/XPath selectors
WWW=		https://github.com/scrapy/frostwork

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.9<2.0:devel/py-maturin@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}typing-extensions>=4.13:devel/py-typing-extensions@${PY_FLAVOR}

USES=		cargo python:3.10+
USE_PYTHON=	autoplist pep517

CARGO_CRATES=	cfg-if-1.0.4 \
		chardetng-1.0.0 \
		displaydoc-0.2.7 \
		encoding_rs-0.8.35 \
		form_urlencoded-1.2.2 \
		heck-0.5.0 \
		html-escape-0.2.13 \
		icu_collections-2.4.0 \
		icu_locale_core-2.4.0 \
		icu_normalizer-2.4.0 \
		icu_normalizer_data-2.4.0 \
		icu_properties-2.4.0 \
		icu_properties_data-2.4.0 \
		icu_provider-2.4.0 \
		idna-1.1.0 \
		idna_adapter-1.2.2 \
		libc-0.2.186 \
		litemap-0.8.3 \
		memchr-2.8.2 \
		once_cell-1.21.4 \
		percent-encoding-2.3.2 \
		portable-atomic-1.13.1 \
		potential_utf-0.1.6 \
		proc-macro2-1.0.106 \
		pyo3-0.29.0 \
		pyo3-build-config-0.29.0 \
		pyo3-ffi-0.29.0 \
		pyo3-macros-0.29.0 \
		pyo3-macros-backend-0.29.0 \
		quote-1.0.46 \
		serde-1.0.229 \
		serde_core-1.0.229 \
		serde_derive-1.0.229 \
		simdutf8-0.1.5 \
		smallvec-1.16.3 \
		stable_deref_trait-1.2.1 \
		syn-2.0.118 \
		syn-3.0.9 \
		synstructure-0.14.0 \
		target-lexicon-0.13.5 \
		tinystr-0.8.5 \
		unicode-ident-1.0.24 \
		url-2.5.8 \
		utf8-width-0.1.8 \
		utf8_iter-1.0.4 \
		writeable-0.6.4 \
		yoke-0.8.4 \
		yoke-derive-0.8.4 \
		zerofrom-0.1.8 \
		zerofrom-derive-0.1.8 \
		zerotrie-0.2.5 \
		zerovec-0.11.9 \
		zerovec-derive-0.11.7
.include <bsd.port.mk>
