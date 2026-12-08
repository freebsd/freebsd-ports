PORTNAME=	aniso8601
PORTVERSION=	6.0.0
PORTREVISION=	1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
PKGNAMESUFFIX=	6

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Library for parsing ISO 8601 strings
WWW=		https://codeberg.org/nielsenb-jf/aniso8601

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}

USES=		cpe python
USE_PYTHON=	autoplist concurrent pep517 unittest
CPE_VENDOR=	aniso8601_project

NO_ARCH=	yes

PORTSCOUT=	limit:^6\.

.include <bsd.port.mk>
