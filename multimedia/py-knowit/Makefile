PORTNAME=	knowit
DISTVERSION=	0.9.2
CATEGORIES=	multimedia python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	eduardo@FreeBSD.org
COMMENT=	Know better your media files
WWW=		https://github.com/ratoaq2/knowit

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}babelfish>=0.6.1:devel/py-babelfish@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}enzyme>=0.5.2:multimedia/py-enzyme@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pymediainfo>0:multimedia/py-pymediainfo@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>=6.0:devel/py-pyyaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}trakit>=0.7.2:multimedia/py-trakit@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pint>=0.20.1:devel/py-pint@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}requests>=2.32.4:www/py-requests@${PY_FLAVOR} \
		mkvtoolnix>0:multimedia/mkvtoolnix

# needs a git checkout
PYTEST_IGNORED_TESTS=	test_repository_knowledge_is_consistent

# enzyme 0.6 reads test4.mkv, which upstream's fixture expects to fail
# (knowit 0.9.2 is locked to enzyme 0.5.2)
PYTEST_BROKEN_TESTS=	test_enzyme_provider_real_media

USES=		python
USE_PYTHON=	autoplist pep517 pytest

NO_ARCH=	yes

.include <bsd.port.mk>
