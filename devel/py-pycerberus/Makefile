PORTNAME=	pycerberus
DISTVERSION=	0.7.1
CATEGORIES=	devel python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	douglas@douglasthrift.net
COMMENT=	Highly flexible, no magic input validation library
WWW=		https://github.com/FelixSchwarz/pycerberus

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}babel>=0.9.5:devel/py-babel@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}six>0:devel/py-six@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	FelixSchwarz
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

OPTIONS_DEFINE=	I18N
I18N_DESC=	Locale-aware messages via Babel (i18n extra)

I18N_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}babel>=0.9.5:devel/py-babel@${PY_FLAVOR}

# PyPI only has a wheel for 0.7.1; the GitHub source has the German
# catalog only as .po, so compile it (package_data ships the .mo).
pre-build:
	cd ${WRKSRC} && ${PYTHON_CMD} -m babel.messages.frontend compile \
		--domain=pycerberus --directory=pycerberus/locales

.include <bsd.port.mk>
