PORTNAME=	caio
PORTVERSION=	1.0.0
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Asynchronous file IO for Python
WWW=		https://github.com/mosquito/caio/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.12<2:devel/py-maturin@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pytest-asyncio>0:devel/py-pytest-asyncio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-timeout>0:devel/py-pytest-timeout@${PY_FLAVOR}

USES=		cargo python
USE_PYTHON=	autoplist concurrent pep517 pytest

CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no

CARGO_CRATES=	bitflags-2.13.2 \
		cfg-if-1.0.5 \
		crossbeam-channel-0.5.17 \
		crossbeam-utils-0.8.23 \
		heck-0.5.0 \
		inventory-0.3.25 \
		io-uring-0.7.17 \
		libc-0.2.191 \
		once_cell-1.21.4 \
		portable-atomic-1.15.0 \
		proc-macro2-1.0.107 \
		pyo3-0.30.1 \
		pyo3-build-config-0.30.1 \
		pyo3-ffi-0.30.1 \
		pyo3-macros-0.30.1 \
		pyo3-macros-backend-0.30.1 \
		quote-1.0.47 \
		rustversion-1.0.23 \
		syn-3.0.10 \
		target-lexicon-0.13.6 \
		unicode-ident-1.0.27 \
		windows-link-0.2.1 \
		windows-sys-0.61.2

post-patch:
# aiomisc-pytest is not available as a port, use pytest-timeout instead
	@${REINPLACE_CMD} -e '/^import aiomisc$$/d' -e 's/@aiomisc\.timeout(/@pytest.mark.timeout(/' ${WRKSRC}/tests/*.py

TEST_ENV=	${MAKE_ENV}
TEST_ARGS=	--disable-plugin-autoload -p asyncio -p timeout --asyncio-mode=auto

# tests as of 1.0.0: 61 passed, 231 skipped, 1 warning in 1.20s

.include <bsd.port.mk>
