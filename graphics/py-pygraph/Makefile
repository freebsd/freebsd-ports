PORTNAME=	pygraph
DISTVERSION=	0.3.0
PORTREVISION=	2
CATEGORIES=	graphics python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Graph manipulation library in pure Python
WWW=		https://pypi.org/project/PyGraph/ \
		https://github.com/jciskey/pygraph

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist pep517

post-patch:
	@${REINPLACE_CMD} -e "s|name='PyGraph'|name='${PORTNAME}'|" ${WRKSRC}/setup.py

.include <bsd.port.mk>
