PORTNAME=	narwhals-dask
PORTVERSION=	0.1.0
CATEGORIES=	math python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	narwhals_dask-${PORTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Dask backend for Narwhals
WWW=		https://github.com/narwhals-dev/narwhals/tree/main/packages/narwhals-dask \
		https://github.com/narwhals-dev/narwhals

LICENSE=	MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}flit-core>=3.12:devel/py-flit-core@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

MAKE_ENV=	SOURCE_DATE_EPOCH=315532800 # 1980-01-01 00:00:00 UTC
NO_ARCH=	yes

.include <bsd.port.mk>
