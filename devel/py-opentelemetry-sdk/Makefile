PORTNAME=	opentelemetry-sdk
PORTVERSION=	1.46.1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	opentelemetry_sdk-${PORTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	OpenTelemetry Python SDK
WWW=		https://github.com/open-telemetry/opentelemetry-python/tree/main/opentelemetry-sdk \
		https://github.com/open-telemetry/opentelemetry-python \
		https://opentelemetry.io/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>=0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}opentelemetry-api>=${PORTVERSION}<${PORTVERSION}_99:devel/py-opentelemetry-api@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-semantic-conventions>=0.67.b${PORTVERSION:E}<0.67.b${PORTVERSION:E}_99:devel/py-opentelemetry-semantic-conventions@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}typing-extensions>=4.5.0:devel/py-typing-extensions@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

OPTIONS_DEFINE=	FILE_CONFIGURATION
FILE_CONFIGURATION_DESC=	JSON/YAML configuration file

FILE_CONFIGURATION_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}opentelemetry-configuration>=0.67.b${PORTVERSION:E}<0.67.b${PORTVERSION:E}_99:devel/py-opentelemetry-configuration@${PY_FLAVOR}

.include <bsd.port.mk>
