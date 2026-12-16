PORTNAME=	openbb-yfinance
DISTVERSION=	2.1.0
PORTREVISION=	1
CATEGORIES=	finance python
MASTER_SITES=	PYPI
MASTER_SITE_SUBDIR=	py3/o/${PORTNAME}
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	${PORTNAME:S/-/_/g}-${DISTVERSION}-py3-none-any
EXTRACT_SUFX=	.whl

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	OpenBB: Yfinance extension for OpenBB
WWW=		https://github.com/openbq-org/OpenBB

LICENSE=	AGPLv3

EXTRACT_DEPENDS=	${UNZIP_CMD}:archivers/unzip
RUN_DEPENDS=		${PYTHON_PKGNAMEPREFIX}fastmcp>=3:misc/py-fastmcp@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}lxml>=4.9:devel/py-lxml@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}openbb-charting>=4.0.0:finance/py-openbb-charting@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}openbb-core>=2.0.1:finance/py-openbb-core@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}openbb-platform-api>=2.0.1:finance/py-openbb-platform-api@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}openbb-technical>=2.0.1:finance/py-openbb-technical@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}pywry>=2.0.4:www/py-pywry@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}yfinance>=1.3:finance/py-yfinance@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517
PEP517_BUILD_DEPEND=	# wheel-only, nothing to build

EXTRACT_CMD=	${UNZIP_CMD}
EXTRACT_BEFORE_ARGS=	-qo
EXTRACT_AFTER_ARGS=	-d ${WRKDIR}
NO_ARCH=	yes
WRKSRC=		${WRKDIR}

# Wheel-only distribution: install the wheel as is
do-build:
	@${MKDIR} ${BUILD_WRKSRC}/dist
	@${CP} ${_DISTDIR}/${DISTNAME}${EXTRACT_SUFX} ${BUILD_WRKSRC}/dist/

.include <bsd.port.mk>
