PORTNAME=	bareos
DISTVERSIONPREFIX=	Release/
DISTVERSION=	26.0.0
CATEGORIES?=	www sysutils
PKGNAMESUFFIX=	-webui-vue

MAINTAINER=	acm@FreeBSD.org
COMMENT=	Vue-based webui to manage Bareos over the web
WWW=		https://www.bareos.org/

LICENSE=	AGPL-3.0-or-later

ONLY_FOR_ARCHS=	amd64

BUILD_DEPENDS=	npm-node24>0:www/npm-node24

USE_GITHUB=	yes

USES=		cpe cmake gettext nodejs:24,build
NO_ARCH=	yes

CMAKE_SOURCE_PATH=	${WRKSRC}/webui-vue
CMAKE_INSTALL_PREFIX=	${STAGEDIR}
CMAKE_ARGS+=	-DSHARE_INSTALL_PREFIX:PATH=${PREFIX}/www \
		-DCMAKE_INSTALL_FULL_SYSCONFDIR:PATH=${PREFIX}/etc \
		-Dsysconfdir=${PREFIX}/etc \
		-Dwebuiconfdir=${PREFIX}/${ETCDIRWEBUI} \
		-DVERSION_STRING=${DISTVERSION} \
		-DBAREOS_FULL_VERSION:STRING=${DISTVERSION}

SUB_FILES=	pkg-message
SUB_LIST+=	ETCDIRWEBUI=${PREFIX}/${ETCDIRWEBUI}

ETCDIRWEBUI=	etc/${PORTNAME}${PKGNAMESUFFIX}
NPM_BIN=	${LOCALBASE}/bin/npm

# to rebuild the deps archive:
#   1. set DEV_UPDATE_MODE=yes
#   2. make makesum build
#   3. upload the *-cache archive
#   4. set DEV_UPDATE_MODE=no
#   5. make clean makesum

DEV_UPDATE_MODE=	no
DEPS_CACHE_DIR=		${WRKSRC}/webui-vue

.if (${DEV_UPDATE_MODE} == "yes")
NPM_ARGS=	install
post-patch:
	@${RM} ${WRKSRC}/webui-vue/package-lock.json

post-build:
	@cd ${DEPS_CACHE_DIR} && ${TAR} czf ${DISTDIR}/${DIST_SUBDIR}/${PORTNAME}${PKGNAMESUFFIX}-cache-${ARCH}-${DISTVERSION}${EXTRACT_SUFX} node_modules
	@${ECHO} "(!!!) Please upload the cache archive: ${DISTDIR}/${DIST_SUBDIR}/${PORTNAME}${PKGNAMESUFFIX}-cache-${ARCH}-${DISTVERSION}${EXTRACT_SUFX}"
.else
MASTER_SITES+=	LOCAL/acm/bareos/:npm_cache
DISTFILES+=	${PORTNAME}${PKGNAMESUFFIX}-cache-${ARCH}-${DISTVERSION}${EXTRACT_SUFX}:npm_cache
NPM_ARGS=	run build

post-extract:
	@${MV} ${WRKDIR}/node_modules ${WRKSRC}
.endif

do-build:
	@cd ${WRKSRC}/webui-vue && \
		${NPM_BIN} ${NPM_ARGS}

post-patch:
	@${REINPLACE_CMD} -e 's/CMAKE_INSTALL_FULL_DATAROOTDIR/CMAKE_INSTALL_DATAROOTDIR/g' \
		${WRKSRC}/webui-vue/CMakeLists.txt

do-install:
	@${ECHO} "Installing in ${WWWDIR}"
	@${MKDIR} ${STAGEDIR}${PREFIX}/${ETCDIRWEBUI}
	@${MKDIR} ${STAGEDIR}${ETCDIR}/bareos-dir.d/console
	@${MKDIR} ${STAGEDIR}${ETCDIR}/bareos-dir.d/profile
	@${MKDIR} ${STAGEDIR}${WWWDIR}
	cd ${WRKSRC}/webui-vue/dist && ${COPYTREE_SHARE} "." \
		${STAGEDIR}${WWWDIR}
	${INSTALL_DATA} ${WRKSRC}/webui-vue/install/bareos/bareos-dir.d/console/admin.conf.example ${STAGEDIR}${ETCDIR}/bareos-dir.d/console/admin.conf.sample
	${INSTALL_DATA} ${WRKSRC}/webui-vue/install/bareos/bareos-dir.d/profile/webui-limited.conf.example ${STAGEDIR}${ETCDIR}/bareos-dir.d/profile/webui-limited.conf.sample
	${INSTALL_DATA} ${WRKSRC}/webui-vue/install/apache/bareos-webui-vue.conf.in ${STAGEDIR}${PREFIX}/${ETCDIRWEBUI}/apache-bareos-webui.conf

.include <bsd.port.mk>
