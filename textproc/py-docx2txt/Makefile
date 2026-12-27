PORTNAME=	docx2txt
DISTVERSION=	0.10
CATEGORIES=	textproc python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Pure python-based utility to extract text and images from docx files
WWW=		https://github.com/ankushshah89/python-docx2txt

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517
NO_ARCH=	yes

post-patch:
	@${REINPLACE_CMD} -e '/^license/d' -e 's/setuptools>=77.0.3/setuptools/' ${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
