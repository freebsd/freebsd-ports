PORTNAME=	mqtt
DISTVERSIONPREFIX=	v
DISTVERSION=	${QT6_VERSION}
CATEGORIES=	net
PKGNAMEPREFIX=	qt6-

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Qt module implementing the MQTT protocol

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}cyclonedx-python-lib>0:textproc/py-cyclonedx-python-lib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}spdx-tools>=0.8.3:misc/py-spdx-tools@${PY_FLAVOR}

USES=		cmake compiler:c++17-lang cpe python:build qt-dist:6
USE_GITHUB=	yes
CPE_PRODUCT=	qt
GH_TUPLE=	qt:qtmqtt:${DISTVERSIONFULL}
USE_LDCONFIG=	${PREFIX}/${QT_LIBDIR_REL}
USE_QT=		base

.include <bsd.port.mk>
