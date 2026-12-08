PORTNAME=	zettarepl
DISTVERSIONPREFIX=	TS-
DISTVERSION=	27.0.0
CATEGORIES=	sysutils python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	ZFS snapshot and replication tool used by TrueNAS
WWW=		https://github.com/truenas/zettarepl

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}croniter>0:sysutils/py-croniter@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}isodate>0:devel/py-isodate@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonschema>0:devel/py-jsonschema@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}paramiko>0:security/py-paramiko@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-dateutil>0:devel/py-python-dateutil@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytz>0:devel/py-pytz@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>0:devel/py-pyyaml@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	truenas
USE_PYTHON=	autoplist concurrent pep517 pytest

NO_ARCH=	yes

PYTEST_BROKEN_TESTS=	test__get_snapshot_to_send__multiple_tasks_retention_policy
# integration-tests need root and a ZFS pool
TEST_ARGS=	tests

post-patch:
	@${REINPLACE_CMD} -e 's|name="zettarepl",|&version="${DISTVERSION}",|' \
		${WRKSRC}/setup.py

.include <bsd.port.mk>
