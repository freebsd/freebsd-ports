PORTNAME=	snmpclitools
PORTVERSION=	0.6.1
PORTREVISION=	3
CATEGORIES=	net-mgmt python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	mhjacks@swbell.net
COMMENT=	Command-line SNMP utilities in Python
WWW=		https://github.com/etingof/snmpclitools

LICENSE=	BSD2CLAUSE

BROKEN=		does not work with pysnmp 7; 0.7.2, the latest release, requires pysnmp<7

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pysnmp>=4.4.4:net-mgmt/py-pysnmp@${PY_FLAVOR}

USES=		python
USE_PYTHON=	concurrent distutils autoplist

NO_ARCH=	yes

.include <bsd.port.mk>
