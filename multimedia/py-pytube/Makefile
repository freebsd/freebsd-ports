PORTNAME=	pytube
DISTVERSION=	17.1.0
PORTREVISION=	0
CATEGORIES=	multimedia python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	nivit@FreeBSD.org
COMMENT=	Python library and command-line utility for downloading YouTube Videos
WWW=		https://github.com/pytube/pytube

LICENSE=	Unlicense
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=63.1.0_4:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0.48.0_1:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

OPTIONS_DEFINE=		JS
OPTIONS_DEFAULT=	JS

JS_DESC=	Deciphers signatures and n values with a JavaScript runtime
JS_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}yt-dlp-ejs>=0.8.0:www/py-yt-dlp-ejs@${PY_FLAVOR}

post-patch:
	@${REINPLACE_CMD} -E \
		-e 's/(setuptools>=)77/\163/1' \
		-e 's/^(license = )("[^"]+")/\1{ text = \2 }/1' \
		-e '/^license-files/d' \
		${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
