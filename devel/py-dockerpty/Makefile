PORTNAME=	dockerpty
PORTVERSION=	0.4.1
PORTREVISION=	4
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Python library to use the pseudo-tty of a docker container
WWW=		https://github.com/d11wtq/dockerpty

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

DEPRECATED=	Abandoned upstream since 2016, no longer used by sysutils/docker-compose
EXPIRATION_DATE=2027-01-31

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}docker>0:sysutils/py-docker@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist distutils

.include <bsd.port.mk>
