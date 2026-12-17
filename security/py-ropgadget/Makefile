PORTNAME=	ropgadget
PORTVERSION=	7.7
PORTREVISION=	1
CATEGORIES=	security python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Tool to search gadgets to facilitate ROP exploitation
WWW=		https://pypi.org/project/ropgadget/ \
		https://github.com/JonathanSalwan/ROPgadget

LICENSE=	BSD-3-Clause

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}capstone>=4.0.1:devel/py-capstone@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

post-patch:
	@${REINPLACE_CMD} -e 's|^package_name = "ROPGadget"|package_name = "${PORTNAME}"|' \
		${WRKSRC}/setup.py

.include <bsd.port.mk>
