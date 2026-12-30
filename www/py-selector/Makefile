PORTNAME=	selector
PORTVERSION=	0.10.1
PORTREVISION=	2
CATEGORIES=	www python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	WSGI request delegation (a.k.a. routing)
WWW=		https://pypi.org/project/selector/

LICENSE=	GPLv2 MIT
LICENSE_COMB=	dual

DEPRECATED=	Abandoned upstream since 2014 and depends on expiring devel/py-resolver, use www/py-werkzeug instead
EXPIRATION_DATE=2027-01-31

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}resolver>=0:devel/py-resolver@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist distutils
NO_ARCH=	yes

.include <bsd.port.mk>
