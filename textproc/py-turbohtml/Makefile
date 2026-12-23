PORTNAME=	turbohtml
PORTVERSION=	1.17.5
CATEGORIES=	textproc python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Fast, fully typed HTML toolkit for Python, powered by a C-accelerated core
WWW=		https://turbohtml.readthedocs.io/en/stable/ \
		https://github.com/tox-dev/turbohtml

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	meson>=1.12.1,1:devel/meson@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}meson-python>=0.22.1:devel/meson-python@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-sbom-backend>=0.1:devel/py-python-sbom-backend@${PY_FLAVOR}

USES=		python shebangfix
USE_PYTHON=	autoplist concurrent pep517

MAKE_ENV=	PYTHON_SBOM_DISABLE=1

SHEBANG_FILES=	tools/generate_version.py

post-install:
	${FIND} ${STAGEDIR}${PYTHON_SITELIBDIR} -name '*.so' -exec ${STRIP_CMD} {} +

.include <bsd.port.mk>
