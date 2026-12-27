PORTNAME=	python-sbom-backend
PORTVERSION=	0.1.1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	python_sbom_backend-${PORTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Add a software bill of materials to wheels built with your existing Python build backend
WWW=		https://python-sbom.readthedocs.io/en/latest/ \
		https://github.com/tox-dev/python-sbom/tree/main/python-sbom-backend \
		https://github.com/tox-dev/python-sbom

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}flit-core>=3.12:devel/py-flit-core@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

MAKE_ENV=	SOURCE_DATE_EPOCH=315532800 # 1980-01-01 00:00:00 UTC
NO_ARCH=	yes

.include <bsd.port.mk>
