PORTNAME=	ibis-framework
PORTVERSION=	12.0.0
PORTREVISION=	1
CATEGORIES=	math python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	ibis_framework-${PORTVERSION}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Portable Python dataframe library
WWW=		https://ibis-project.org/ \
		https://github.com/ibis-project/ibis

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>=0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}atpublic>=2.3:devel/py-atpublic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}parsy>=2:devel/py-parsy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-dateutil>=2.8.2:devel/py-python-dateutil@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}sqlglot>=23.4:databases/py-sqlglot@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}toolz>=0.11:devel/py-toolz@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}typing-extensions>=4.3.0:devel/py-typing-extensions@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tzdata>=2022.7:devel/py-tzdata@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

OPTIONS_DEFINE=	DUCKDB
OPTIONS_DEFAULT=DUCKDB
DUCKDB_DESC=	DuckDB support

DUCKDB_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}duckdb>=0.10.3:databases/py-duckdb@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}numpy>=1.23.2,1<3,1:math/py-numpy@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}packaging>=21.3:devel/py-packaging@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}pandas>=1.5.3,1<4,1:math/py-pandas@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}pyarrow>=10.0.1:databases/py-pyarrow@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}rich>=12.4.4:textproc/py-rich@${PY_FLAVOR}

.include <bsd.port.mk>
