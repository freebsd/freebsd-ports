PORTNAME=	openshot
DISTVERSIONPREFIX=	v
DISTVERSION=	4.0.0
CATEGORIES=	multimedia

MAINTAINER=	tatsuki_makino@hotmail.com
COMMENT=	OpenShot Video Editor
WWW=		https://www.openshot.org/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}libopenshot>=1.0.0:multimedia/libopenshot@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}sentry-sdk>=0:devel/py-sentry-sdk@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyzmq>=0:net/py-pyzmq@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}distro>=0:sysutils/py-distro@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}requests>=0:www/py-requests@${PY_FLAVOR}

USES=		desktop-file-utils pyqt:6 python shared-mime-info shebangfix
USE_GITHUB=	yes
GH_ACCOUNT=	OpenShot
GH_PROJECT=	${PORTNAME}-qt
USE_PYQT=	pyqt6
USE_PYTHON=	optsuffix pep517
SHEBANG_FILES=	src/language/generate_translations.py\
		src/language/show_translations.py\
		src/language/test_translations.py
EXTRACT_AFTER_ARGS=	--no-same-owner --no-same-permissions\
		--exclude '${GH_PROJECT_DEFAULT}-${GH_TAGNAME_EXTRACT}/installer/'
NO_ARCH=	yes

OPTIONS_DEFINE=	DOCS
OPTIONS_DEFAULT=
.if 1
DOCS_BUILD_DEPENDS=	${FLAVORS:[1]}-sphinx>=0:textproc/py-sphinx \
			${FLAVORS:[1]}-sphinx_rtd_theme>=0:textproc/py-sphinx_rtd_theme
.else
DOCS_BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}sphinx>=0:textproc/py-sphinx@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}sphinx_rtd_theme>=0:textproc/py-sphinx_rtd_theme@${PY_FLAVOR}
DOCS_BINARY_ALIAS=	sphinx-build=sphinx-build-${PYTHON_VER}
.endif
DOCS_PORTDOCS=	*

do-build-DOCS-on:
	@(cd ${BUILD_WRKSRC}/doc; if ! ${DO_MAKE_BUILD} html; then \
		(${ECHO_CMD} "===> ${.TARGET} failed unexpectedly.") | ${FMT_80} ; \
		${FALSE}; \
		fi)

do-install-DOCS-on:
	@(cd ${INSTALL_WRKSRC}/doc/_build &&\
		${COPYTREE_SHARE} html ${STAGEDIR}${DOCSDIR} "-not -name \.*")

post-install: # dist-info contents differ between setuptools versions (licenses/ subdirectory)
	@cd ${STAGEDIR}${PREFIX} && ${FIND} ${PYTHON_SITELIBDIR:S|^${PREFIX}/||}/*.dist-info \
		-type f >> ${TMPPLIST}

.include <bsd.port.mk>
