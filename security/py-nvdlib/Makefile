PORTNAME=	nvdlib
DISTVERSIONPREFIX=	v
DISTVERSION=	0.9.0
CATEGORIES=	security python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	jadawin@FreeBSD.org
COMMENT=	Simple NIST NVD API wrapper library
WWW=		https://github.com/vehemont/nvdlib

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}requests>=2.32.3<3:www/py-requests@${PY_FLAVOR}

USES=		python:3.11+
USE_GITHUB=	yes
GH_ACCOUNT=	vehemont
GH_PROJECT=	nvdlib
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

# setuptools < 77 does not support SPDX license expressions
post-patch:
	@${REINPLACE_CMD} -e 's|^license = "MIT"|license = {text = "MIT"}|' \
		-e '/^license-files/d' ${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
