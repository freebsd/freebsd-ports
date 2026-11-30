PORTNAME=	edge-tts
PORTVERSION=	7.4.1
CATEGORIES=	audio python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	edge_tts-${PORTVERSION}

MAINTAINER=	olivier@FreeBSD.org
COMMENT=	Use Microsoft Edge's online text-to-speech service
WWW=		https://github.com/rany2/edge-tts

LICENSE=	LGPL3 MIT
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiohttp>=3.8.0<4.0.0:www/py-aiohttp@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}certifi>=2023.11.17:security/py-certifi@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tabulate>=0.4.4<1.0.0:devel/py-tabulate@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}typing-extensions>=4.1.0<5.0.0:devel/py-typing-extensions@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

# XXX: drop once devel/py-setuptools >= 77 (PEP 639 license fields)
post-patch:
	@${REINPLACE_CMD} -e 's|"setuptools>=77"|"setuptools"|' \
		-e '/^license-files =/d' \
		-e 's|^license = \(".*"\)|license = { text = \1 }|' \
		${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
