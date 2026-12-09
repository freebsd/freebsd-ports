PORTNAME=	pySMART
DISTVERSIONPREFIX=	v
DISTVERSION=	1.4.3
CATEGORIES=	sysutils python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	Python wrapper for smartctl from smartmontools
WWW=		https://github.com/truenas/py-SMART

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>0:devel/py-setuptools-scm@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}chardet>0:textproc/py-chardet@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}humanfriendly>0:textproc/py-humanfriendly@${PY_FLAVOR} \
		smartctl:sysutils/smartmontools

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	truenas
GH_PROJECT=	py-SMART
USE_PYTHON=	autoplist concurrent pep517 pytest

MAKE_ENV=	SETUPTOOLS_SCM_PRETEND_VERSION=${DISTVERSION}

NO_ARCH=	yes

.include <bsd.port.mk>
