PORTNAME=	scverse-misc
PORTVERSION=	0.1.10
PORTREVISION=	1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	scverse_misc-${PORTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Miscellaneous utility code used by scverse packages
WWW=		https://misc.scverse.org/stable/ \
		https://github.com/scverse/scverse-misc

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatch-vcs>=0:devel/py-hatch-vcs@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}hatchling>=0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}session-info2>=0:devel/py-session-info2@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

OPTIONS_DEFINE=	LOGGING RICH SETTINGS
OPTIONS_DEFAULT=SETTINGS
LOGGING_DESC=	Shared logging for scverse packages
RICH_DESC=	Logger rendering via rich
SETTINGS_DESC=	Settings class via Pydantic Settings

LOGGING_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pydantic2>=0:devel/py-pydantic2@${PY_FLAVOR}
RICH_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}rich>=0:textproc/py-rich@${PY_FLAVOR}
SETTINGS_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pydantic-settings>=0:devel/py-pydantic-settings@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}python-dotenv>=0:www/py-python-dotenv@${PY_FLAVOR}

.include <bsd.port.pre.mk>

.if ${PYTHON_REL} < 31300
RUN_DEPENDS+=	${PYTHON_PKGNAMEPREFIX}typing-extensions>=0:devel/py-typing-extensions@${PY_FLAVOR}
.endif

.include <bsd.port.post.mk>
