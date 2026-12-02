PORTNAME=	pytest-translations
DISTVERSION=	5.0.0
PORTEPOCH=	1
CATEGORIES=	devel python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	meka@sys.it.com
COMMENT=	Test translation files with pytest
WWW=		https://github.com/Thermondo/pytest-translations

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}poetry-core>=1.0.0:devel/py-poetry-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}poetry-dynamic-versioning>=0:devel/py-poetry-dynamic-versioning@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}enchant>=0:textproc/py-enchant@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}polib>=0:devel/py-polib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest>=0:devel/py-pytest@${PY_FLAVOR}
TEST_DEPENDS=	de-hunspell>=0:german/hunspell

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	thermondo
USE_PYTHON=	autoplist concurrent pep517 pytest

TEST_ENV=	ENCHANT_CONFIG_DIR=${WRKDIR}/enchant \
		PYTEST_PLUGINS=pytest_translations \
		PYTHONPATH=${WRKSRC}

NO_ARCH=	yes

post-patch:
	${REINPLACE_CMD} -e '/^version = /s|0.0.0|${DISTVERSION}|' ${WRKSRC}/pyproject.toml

pre-test:
	${MKDIR} ${WRKDIR}/enchant/hunspell
	${LN} -sf ${LOCALBASE}/share/hunspell/de_DE.aff ${WRKDIR}/enchant/hunspell/de.aff
	${LN} -sf ${LOCALBASE}/share/hunspell/de_DE.dic ${WRKDIR}/enchant/hunspell/de.dic

.include <bsd.port.mk>
