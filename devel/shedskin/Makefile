PORTNAME=	shed-skin
DISTVERSIONPREFIX=	v
DISTVERSION=	1.0
DISTVERSIONSUFFIX=	-2
CATEGORIES=	devel python
#MASTER_SITES=	PYPI # no test files
DISTNAME=	${PORTNAME:S/-/_/g}-${PORTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Restricted Python-to-C++ compiler
WWW=		https://shedskin.github.io/ \
		https://github.com/shedskin/shedskin

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	boehm-gc>0:devel/boehm-gc \
		pcre>0:devel/pcre

USES=		python
USE_PYTHON=	pep517 autoplist noflavors pytest

USE_GITHUB=	yes
GH_ACCOUNT=	shedskin
GH_PROJECT=	shedskin

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
TEST_WRKSRC=	${WRKSRC}/tests
TEST_ARGS=	--disable-plugin-autoload \
		--ignore=test_mod_math/test_mod_math.py \
		--ignore=test_mod_select/test_mod_select.py \
		--ignore=test_mod_stat/test_mod_stat.py

PLIST_FILES=	libexec/shedskin # workaround for https://github.com/shedskin/shedskin/issues/1242

post-install: # create shell wrapper for bin/shedskin, see https://github.com/shedskin/shedskin/issues/1242
	@${MV} ${STAGEDIR}${PREFIX}/bin/shedskin ${STAGEDIR}${PREFIX}/libexec/shedskin
	@${ECHO_CMD} '#!/bin/sh' > ${STAGEDIR}${PREFIX}/bin/shedskin
	@${ECHO_CMD} 'export LDFLAGS=-pthread' >> ${STAGEDIR}${PREFIX}/bin/shedskin
	@${ECHO_CMD} 'exec ${PYTHON_CMD} ${PREFIX}/libexec/shedskin "$$@"' >> ${STAGEDIR}${PREFIX}/bin/shedskin
	@${CHMOD} +x ${STAGEDIR}${PREFIX}/bin/shedskin

post-extract:
	@${RM} ${WRKSRC}/tests/test_ops_assignment/test_ops_assignment.py.orig

post-patch:
	# adjust FLAGS placed into generated makefiles
	@${REINPLACE_CMD} -e ' \
		s|^CXX?=.*|CXX?=${CXX}|; \
		s|^CXXFLAGS?=.*|& -I${PREFIX}/include |; \
		s|^LDLIBS?=.*|& -pthread |; \
		' ${WRKSRC}/shedskin/resources/flags/FLAGS
	# adjust pyproject.toml for the difference between GH and PYPI tarballs
	@${REINPLACE_CMD} \
		-e 's/name = "shedskin"/name = "shed-skin"/' \
		${WRKSRC}/pyproject.toml

# tests as of 0.9.10: 2 failed, 627 passed in 343.34s (0:05:43), AttributeError: module 'itertools' has no attribute 'batched', see https://github.com/shedskin/shedskin/issues/555
# tests as of 0.9.11: 22 failed, 655 passed in 16.66s (failures are due to tests switching to Python-3.13 or later only features)
# tests as of 0.9.14: 138 failed, 1720 passed, 14 warnings, 2 errors in 116.00s (0:01:55)
# tests as of 1.0: 245 failed, 2686 passed, 18 warnings in 163.71s (0:02:43) # many test failures are because tests expect python-3.15, the upstream is notified

.include <bsd.port.mk>
