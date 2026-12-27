PORTNAME=	tinyprog
DISTVERSION=	1.0.23
CATEGORIES=	cad python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Programmer for TinyFPGA boards using the TinyFPGA USB Bootloader
WWW=		https://github.com/tinyfpga/TinyFPGA-Bootloader

LICENSE=	GPLv2
LICENSE_FILE=	${WRKDIR}/${GH_PROJECT}-${GH_TAGNAME}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}intelhex>0:devel/py-intelhex@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonmerge>0:devel/py-jsonmerge@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyserial>0:comms/py-pyserial@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyusb>0:devel/py-pyusb@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}six>0:devel/py-six@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tqdm>0:misc/py-tqdm@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	tinyfpga
GH_PROJECT=	TinyFPGA-Bootloader
GH_TAGNAME=	tinyprog-${DISTVERSION}
WRKSRC_SUBDIR=	programmer

USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

.include <bsd.port.mk>
