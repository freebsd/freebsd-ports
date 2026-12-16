PORTNAME=	pysnmp
DISTVERSIONPREFIX=	v
DISTVERSION=	7.1.35
CATEGORIES=	net-mgmt python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	mhjacks@swbell.net
COMMENT=	SNMP framework for Python
WWW=		https://github.com/lextudio/pysnmp

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE.rst

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}flit-core>=3.9.0:devel/py-flit-core@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pyasn1>=0.6.4:devel/py-pyasn1@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	lextudio
USE_PYTHON=	autoplist concurrent pep517

DOCSDIR=	${PREFIX}/share/doc/${PYTHON_PKGNAMEPREFIX}${PORTNAME}
EXAMPLESDIR=	${PREFIX}/share/examples/${PYTHON_PKGNAMEPREFIX}${PORTNAME}

NO_ARCH=	yes

PORTDOCS=	*
PORTEXAMPLES=	*

OPTIONS_DEFINE=		CRYPTO DOCS EXAMPLES MIBCOMPILER
OPTIONS_DEFAULT=	CRYPTO MIBCOMPILER

CRYPTO_DESC=		SNMPv3 privacy (encryption) via py-cryptography
MIBCOMPILER_DESC=	On-demand MIB compilation via py-pysmi

CRYPTO_USE=	PYTHON=cryptography

MIBCOMPILER_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pysmi>=1.3.0:net-mgmt/py-pysmi@${PY_FLAVOR}

post-patch:
	@${REINPLACE_CMD} -e 's|^DEFAULT_SOURCES = \[|&"file://${LOCALBASE}/share/snmp/mibs", |' \
		${WRKSRC}/pysnmp/smi/compiler.py
	@${RM} ${WRKSRC}/pysnmp/smi/compiler.py.bak

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	(cd ${WRKSRC}/docs/source/docs && \
	    ${COPYTREE_SHARE} . ${STAGEDIR}${DOCSDIR})

post-install-EXAMPLES-on:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	(cd ${WRKSRC}/examples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR})

.include <bsd.port.mk>
