PORTNAME=		rfl-settings
DISTVERSION=	1.11.0
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=		${PORTNAME:S/-/_/}-${DISTVERSION}

MAINTAINER=	Haizy212 <Haizy212@users.noreply.github.com>
COMMENT=		Rackslab Foundation Library: settings package
WWW=			https://github.com/rackslab/RFL

LICENSE=		LGPL3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}rfl-core>=1.11.0:devel/py-rfl-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>=5.1:devel/py-pyyaml@${PY_FLAVOR}

USES=			python
USE_PYTHON=		autoplist concurrent pep517

NO_ARCH=		yes

.include <bsd.port.mk>
