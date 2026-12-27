PORTNAME=	s4cmd
DISTVERSION=	2.1.0.20240721
CATEGORIES=	net python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Command line client for S3 storage
WWW=		https://github.com/bloomreach/s4cmd

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}boto3>=1.3.1:www/py-boto3@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytz>=2016.4:devel/py-pytz@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	bloomreach
GH_TAGNAME=	9f790d9b885b7f44991040bb4b19081a9265fac6
USE_PYTHON=	autoplist concurrent pep517

post-patch:
	@${REINPLACE_CMD} -e 's|^__version__ = "2.1.0"|__version__ = "${DISTVERSION}"|' \
		${WRKSRC}/setup.py

.include <bsd.port.mk>
