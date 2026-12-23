PORTNAME=	tox-toml-fmt
PORTVERSION=	1.13.1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	tox_toml_fmt-${PORTVERSION}${EXTRACT_SUFX}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Format tox.toml files
WWW=		https://tox-toml-fmt.readthedocs.io/en/latest/ \
		https://github.com/tox-dev/toml-fmt/tree/main/tox-toml-fmt \
		https://github.com/tox-dev/toml-fmt

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.16:devel/py-maturin@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-sbom-backend>=0.1.1:devel/py-python-sbom-backend@${PY_FLAVOR}

USES=		cargo python
USE_PYTHON=	autoplist concurrent pep517

CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no
MAKE_ENV=	PYTHON_SBOM_DISABLE=1
WRKSRC=		${WRKDIR}/tox_toml_fmt-${PORTVERSION}

.include <bsd.port.mk>
