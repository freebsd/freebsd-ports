PORTNAME=	puddletag
DISTVERSION=	2.5.0
PORTREVISION=	3
CATEGORIES=	audio python
# See https://www.bugs.gentoo.org/948095
MASTER_SITES=	https://dev.gentoo.org/~billie/distfiles/
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	${PORTNAME}-${DISTVERSION}_p1

MAINTAINER=	dtxdf@FreeBSD.org
COMMENT=	Powerful, simple, audio tag editor
WWW=		https://puddletag.net

LICENSE=	GPLv2 GPLv3
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}configobj>=0:devel/py-configobj@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mutagen>=0:audio/py-mutagen@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyparsing>=0:devel/py-pyparsing@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}unidecode>=0:converters/py-unidecode@${PY_FLAVOR} \
		chromaprint>=0:audio/chromaprint

USES=		desktop-file-utils pyqt:6 python
USE_PYQT=	pyqt6:run
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

OPTIONS_DEFINE=		LEVENSHTEIN LXML PYACOUSTID
OPTIONS_DEFAULT=	LEVENSHTEIN LXML PYACOUSTID

LEVENSHTEIN_DESC=	Enable better string matching
LXML_DESC=		Enable better HTML parsing
PYACOUSTID_DESC=	Enable support for tagging audio files using web based Tag Sources

LEVENSHTEIN_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}levenshtein>=0:devel/py-levenshtein@${PY_FLAVOR}
LXML_RUN_DEPENDS=		${PYTHON_PKGNAMEPREFIX}lxml>=0:devel/py-lxml@${PY_FLAVOR}
PYACOUSTID_RUN_DEPENDS=		${PYTHON_PKGNAMEPREFIX}pyacoustid>=0:audio/py-pyacoustid@${PY_FLAVOR}

.include <bsd.port.mk>
