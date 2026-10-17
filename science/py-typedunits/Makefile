PORTNAME=	typedunits
DISTVERSIONPREFIX=	v
DISTVERSION=	0.0.2
CATEGORIES=	science python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	patrick@crandol.com
COMMENT=	Units and dimensions library with protobuf serialization
WWW=		https://github.com/quantumlib/TypedUnits

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

# setup.py passes the run dependencies as setup_requires too
BUILD_DEPENDS=	${PY_DEPENDS} \
		${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PY_DEPENDS}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	quantumlib
GH_PROJECT=	TypedUnits
USE_PYTHON=	autoplist concurrent cython cython_run pep517

PY_DEPENDS=	${PYTHON_PKGNAMEPREFIX}attrs>0:devel/py-attrs@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=1.23.0,1:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}protobuf>=4.25:devel/py-protobuf@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyparsing>0:devel/py-pyparsing@${PY_FLAVOR}

# setup.py takes the version from version/version.txt, which only
# upstream's release workflow writes
post-patch:
	@${MKDIR} ${WRKSRC}/version
	@${ECHO_CMD} ${DISTVERSION} > ${WRKSRC}/version/version.txt

post-install:
	${FIND} ${STAGEDIR}${PYTHON_SITELIBDIR} -name '*.so' -exec ${STRIP_CMD} {} +

.include <bsd.port.mk>
