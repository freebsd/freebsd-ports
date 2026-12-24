PORTNAME=	binarycookies
PORTVERSION=	2.5.0
CATEGORIES=	www python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	danfe@FreeBSD.org
COMMENT=	Binary cookies (de)serializer written in Python
WWW=		https://pypi.org/project/binarycookies/ \
		https://dan1elt0m.github.io/binarycookies/

LICENSE=	MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}poetry-core>=0:devel/py-poetry-core@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pydantic>=0:devel/py-pydantic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}rich>=0:textproc/py-rich@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

post-patch:
# Do not pick up leftovers (*.orig files etc.) when making the package
	@${REINPLACE_CMD} -e '/^packages =/s|",|/*.py&|' \
		${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
