PORTNAME=	imapclient
DISTVERSION=	4.3.0
CATEGORIES=	mail python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	meka@sys.it.com
COMMENT=	Easy to use, Pythonic and complete IMAP client library
WWW=		https://github.com/mjs/imapclient

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=61:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}six>=0:devel/py-six@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	mjs
USE_PYTHON=	autoplist concurrent pep517 pytest
TEST_ARGS=	--deselect=tests/test_imapclient.py::TestCreateIMAP4::test_python_38_rejects_connect_timeout

NO_ARCH=	yes

post-extract:
	@${TOUCH} ${WRKSRC}/tests/__init__.py

.include <bsd.port.mk>
