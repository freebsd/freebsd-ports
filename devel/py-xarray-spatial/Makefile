PORTNAME=	xarray-spatial
PORTVERSION=	0.10.20
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	xarray_spatial-${PORTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Xarray-based spatial analysis tools
WWW=		https://xarray-spatial.readthedocs.io/en/stable/ \
		https://github.com/xarray-contrib/xarray-spatial

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}param>=0:devel/py-param@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyct>=0:misc/py-pyct@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools>=54.1.2:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numba>=0.60:devel/py-numba@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=2.0,1<2.6,1:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pandas>=2.2.2,1:math/py-pandas@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scipy>=1.13,1:science/py-scipy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}urllib3>=2.7,1:net/py-urllib3@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}xarray>=2025.11:devel/py-xarray@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

.include <bsd.port.mk>
