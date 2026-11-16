PORTNAME=	zabbix-utils
DISTVERSION=	2.0.5
CATEGORIES=	net-mgmt python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	zabbix_utils-${DISTVERSION}

MAINTAINER=	kirill@varnakov.com
COMMENT=	Official Python library for Zabbix API, sender and get protocols
WWW=		https://github.com/zabbix/python-zabbix-utils

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

OPTIONS_DEFINE=	ASYNC

ASYNC_DESC=		Asynchronous Zabbix API support
ASYNC_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiohttp>=3<4:www/py-aiohttp@${PY_FLAVOR}

.include <bsd.port.mk>
