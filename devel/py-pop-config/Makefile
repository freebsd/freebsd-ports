PORTNAME=	pop-config
PORTVERSION=	8.0.2
PORTREVISION=	2
CATEGORIES=	devel python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	krion@FreeBSD.org
COMMENT=	Tool for creating configuration options for pop projects
WWW=		https://gitlab.com/saltstack/pop/pop-config

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}dict-toolbox>=0:sysutils/py-dict-toolbox@${PY_FLAVOR}

USES=		python
USE_GITLAB=	yes
GL_ACCOUNT=	saltstack/pop
GL_TAGNAME=	1eff06ef08c51355dd27165abeacaeb7d03f2f8f
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

OPTIONS_DEFINE=	ASYNC
ASYNC_DESC=	Asynchronous logging plugins (pop_config.log.async*)

ASYNC_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiologger>=0:devel/py-aiologger@${PY_FLAVOR}

.include <bsd.port.mk>
