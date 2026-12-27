PORTNAME=	apollo-fpga
DISTVERSION=	1.1.1
CATEGORIES=	cad python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	apollo_fpga-${DISTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Python library and host tools for Apollo FPGA debug controllers
WWW=		https://github.com/greatscottgadgets/apollo

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=63.1.0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools-git-versioning>=3.2.2:devel/py-setuptools-git-versioning@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}deprecation>=2.1.0:devel/py-deprecation@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}prompt-toolkit>3.0.16:devel/py-prompt-toolkit@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyusb>1.1.1:devel/py-pyusb@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyvcd>=0.2.4:cad/py-pyvcd@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyxdg>=0.27:devel/py-pyxdg@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}

do-test:
	@cd ${TEST_WRKSRC} && ${SETENV} ${TEST_ENV} ${PYTHON_CMD} -m unittest apollo_fpga.protocol.jtag_svf -v

# tests as of 1.1.1: Ran 17 tests in 0.003s OK

.include <bsd.port.mk>
