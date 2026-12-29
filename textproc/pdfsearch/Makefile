PORTNAME=		pdfsearch
DISTVERSION=	0.0.1
CATEGORIES=	textproc python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=		${PORTNAME}-${DISTVERSION}

MAINTAINER=	Haizy212 <Haizy212@users.noreply.github.com>
COMMENT=		Search PDFs and show matches
WWW=			https://pypi.org/project/pdfsearch/

LICENSE=		MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pdfminer.six>=0:textproc/py-pdfminer.six@${PY_FLAVOR}

USES=			python
USE_PYTHON=		autoplist concurrent pep517

NO_ARCH=		yes

.include <bsd.port.mk>
