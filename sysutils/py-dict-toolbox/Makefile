PORTNAME=	dict-toolbox
DISTVERSIONPREFIX=	v
DISTVERSION=	5.0.0
CATEGORIES=	sysutils python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	krion@FreeBSD.org
COMMENT=	Collection of python dictionary management tools
WWW=		https://gitlab.com/vmware/pop/dict-toolbox

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiofiles>=0.7.0:devel/py-aiofiles@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}msgpack>=0.5:devel/py-msgpack@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>=6.0.1:devel/py-pyyaml@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}Jinja2>=3.0.1:devel/py-Jinja2@${PY_FLAVOR}

USES=		python
USE_GITLAB=	yes
GL_ACCOUNT=	vmware/pop
USE_PYTHON=	autoplist pep517 pytest

NO_ARCH=	yes

# tests as of 5.0.0: 1 failed, 104 passed (test_compare_sls_vs_yaml_with_jinja: yaml ScannerError on an OrderedDict repr, a test/yaml incompatibility upstream)

.include <bsd.port.mk>
