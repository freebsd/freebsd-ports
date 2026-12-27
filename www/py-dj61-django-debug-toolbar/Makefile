PORTNAME=	django-debug-toolbar
DISTVERSION=	9.0.0
CATEGORIES=	www python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}dj61-
DISTNAME=	django_debug_toolbar-${PORTVERSION}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Configurable set of panels to display debug information
WWW=		https://django-debug-toolbar.readthedocs.io/en/latest/ \
		https://github.com/django-commons/django-debug-toolbar

LICENSE=	BSD-3-Clause OFL-1.1
LICENSE_COMB=	multi
LICENSE_FILE_BSD-3-Clause=	${WRKSRC}/LICENSE
LICENSE_FILE_OFL-1.1=	${WRKSRC}/debug_toolbar/static/debug_toolbar/fonts/OFL-Geist.txt


BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>=0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}django61>=5.2:www/py-django61@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}sqlparse>=0.2.0:databases/py-sqlparse@${PY_FLAVOR}

USES=		cpe python:3.12+
USE_PYTHON=	autoplist concurrent pep517
CPE_VENDOR=	jazzband
CPE_PRODUCT=	django_debug_toolbar

CONFLICTS_INSTALL=	${PYTHON_PKGNAMEPREFIX}*django-debug-toolbar

NO_ARCH=	yes

.include <bsd.port.mk>
