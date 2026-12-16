PORTNAME=	opentelemetry-instrumentation-sqlalchemy
DISTVERSION=	0.67b1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	opentelemetry_instrumentation_sqlalchemy-${DISTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	OpenTelemetry SQLAlchemy instrumentation
WWW=		https://github.com/open-telemetry/opentelemetry-python-contrib/tree/main/instrumentation/opentelemetry-instrumentation-sqlalchemy \
		https://github.com/open-telemetry/opentelemetry-python-contrib \
		https://opentelemetry.io/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>=0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}opentelemetry-api>=1.12<2:devel/py-opentelemetry-api@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-instrumentation>=${PORTVERSION}<${PORTVERSION}_99:devel/py-opentelemetry-instrumentation@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-semantic-conventions>=${PORTVERSION}<${PORTVERSION}_99:devel/py-opentelemetry-semantic-conventions@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>=21.0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wrapt>=1.11.2:devel/py-wrapt@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

OPTIONS_RADIO=	INSTRUMENTS
OPTIONS_RADIO_INSTRUMENTS=	SQLALCHEMY20 SQLALCHEMY21
OPTIONS_DEFAULT=SQLALCHEMY21
INSTRUMENTS_DESC=	Instrumentation library
SQLALCHEMY20_DESC=	Instrumentation library via SQLAlchemy 2.0
SQLALCHEMY21_DESC=	Instrumentation library via SQLAlchemy 2.1

INSTRUMENTS_SQLALCHEMY20_RUN_DEPENDS=${PYTHON_PKGNAMEPREFIX}sqlalchemy20>=1.4.3<2.2.0:databases/py-sqlalchemy20@${PY_FLAVOR}
INSTRUMENTS_SQLALCHEMY21_RUN_DEPENDS=${PYTHON_PKGNAMEPREFIX}sqlalchemy21>=1.4.3<2.2.0:databases/py-sqlalchemy21@${PY_FLAVOR}

.include <bsd.port.mk>
