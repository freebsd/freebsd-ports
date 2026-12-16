PORTNAME=	nginx-proxy-manager
DISTVERSIONPREFIX=	v
DISTVERSION=	2.17.1
CATEGORIES=	www

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Web interface to manage nginx as a reverse proxy
WWW=		https://nginxproxymanager.com/

LICENSE=	MIT APACHE20 BSD0CLAUSE BSD2CLAUSE BSD3CLAUSE BlueOak ISCL PD PSFL
LICENSE_COMB=	multi
LICENSE_NAME_BlueOak=	Blue Oak Model License 1.0.0
LICENSE_FILE_BlueOak=	${WRKSRC}/backend/node_modules/minipass/LICENSE.md
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE
LICENSE_PERMS_BlueOak=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	the build kit contains prebuilt amd64 binaries of the frontend toolchain

RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}certbot>0:security/py-certbot@${PY_FLAVOR} \
		${LOCALBASE}/libexec/nginx/ngx_stream_module.so:www/nginx

USES=		cpe gmake nodejs:build,run python
CPE_VENDOR=	jc21
CPE_PRODUCT=	nginx_proxy_manager
USE_GITHUB=	yes
GH_ACCOUNT=	NginxProxyManager
USE_RC_SUBR=	nginx_proxy_manager

MASTER_SITES+=	https://github.com/joneum/FreeBSD-NginxProxyManager/releases/download/${DISTVERSION}/:buildkit
DISTFILES+=	${PORTNAME}-buildkit-${DISTVERSION}.tar.xz:buildkit

MAKE_ENV+=	HOME=${WRKDIR}

SUB_FILES=	newsyslog.conf nginx-proxy-manager-logrotate nginx-proxy-manager.cron \
		pkg-message
SUB_LIST=	NPM_DATADIR=${NPM_DATADIR} \
		NPM_LOGDIR=${NPM_LOGDIR} \
		NPM_RUNDIR=${NPM_RUNDIR} \
		NPM_USER=${USERS} \
		PYTHON_PKGNAMEPREFIX=${PYTHON_PKGNAMEPREFIX}

USERS=		nginxpm
GROUPS=		nginxpm

OPTIONS_DEFINE=	DNSMULTI
OPTIONS_DEFAULT=	DNSMULTI
DNSMULTI_DESC=	DNS challenges with the DNS providers of lego (DnsMulti)
DNSMULTI_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}certbot-dns-manager>0:security/py-certbot-dns-manager@${PY_FLAVOR}

NPM_DATADIR=	/var/db/${PORTNAME}
NPM_LOGDIR=	/var/log/${PORTNAME}
NPM_RUNDIR=	/var/run/${PORTNAME}
NPM_ADDONS=	bcrypt better-sqlite3 sqlite3

NPM_DNS=	cloudflare cpanel digitalocean dnsimple dnsmadeeasy dnsmulti \
		gandi google linode luadns nsone ovh powerdns rfc2136 route53

post-extract:
	${MV} ${WRKDIR}/backend/node_modules ${WRKSRC}/backend
	${MV} ${WRKDIR}/frontend/node_modules ${WRKSRC}/frontend

post-patch:
	${GREP} -rlE --null --exclude-dir=node_modules --exclude-dir=test \
		'/data/|/etc/letsencrypt|/etc/nginx/|/tmp/nginx/body|/var/lib/nginx/cache|/var/www/html|/app/frontend|%%[A-Z_]+%%' \
		${WRKSRC}/backend ${WRKSRC}/docker/rootfs/etc | ${XARGS} -0 ${REINPLACE_CMD} \
		-e 's|/data/logs|${NPM_LOGDIR}|g' \
		-e 's|/data/|${NPM_DATADIR}/|g' \
		-e 's|/etc/letsencrypt\.ini|${ETCDIR}/letsencrypt.ini|g' \
		-e 's|/etc/letsencrypt|${NPM_DATADIR}/letsencrypt|g' \
		-e 's|/etc/nginx/|${ETCDIR}/|g' \
		-e 's|/tmp/nginx/body|${NPM_DATADIR}/tmp/body|g' \
		-e 's|/var/lib/nginx/cache|${NPM_DATADIR}/cache|g' \
		-e 's|/var/www/html|${WWWDIR}/html|g' \
		-e 's|/app/frontend|${WWWDIR}/frontend|g' \
		-e 's|%%ETCDIR%%|${ETCDIR}|g' \
		-e 's|%%LOCALBASE%%|${LOCALBASE}|g' \
		-e 's|%%NPM_RUNDIR%%|${NPM_RUNDIR}|g' \
		-e 's|%%PYTHON_CMD%%|${PYTHON_CMD}|g' \
		-e 's|%%PYTHON_PKGNAMEPREFIX%%|${PYTHON_PKGNAMEPREFIX}|g'
	${ECHO_CMD} "config-dir = ${NPM_DATADIR}/letsencrypt" >> ${WRKSRC}/docker/rootfs/etc/letsencrypt.ini
	${REINPLACE_CMD} -e 's|"version": "2\.0\.0"|"version": "${DISTVERSION}"|' \
		${WRKSRC}/backend/package.json ${WRKSRC}/frontend/package.json
	${FIND} ${WRKSRC}/backend ${WRKSRC}/frontend ${WRKSRC}/docker -name '*.bak' -delete

do-build:
	cd ${WRKSRC}/backend && ${PYTHON_CMD} -c 'import json, sys; f = "certbot/dns-plugins.json"; \
		d = json.load(open(f)); d["dnsmulti"]["package_name"] = "certbot-dns-manager"; \
		json.dump({k: d[k] for k in sys.argv[1:]}, open(f, "w"), indent="\t")' ${NPM_DNS}
.for m in ${NPM_ADDONS}
	cd ${WRKSRC}/backend/node_modules/${m} && ${SETENV} ${MAKE_ENV} \
		CFLAGS="${CFLAGS} -I${LOCALBASE}/include" \
		CXXFLAGS="${CXXFLAGS} -I${LOCALBASE}/include" \
		PYTHON=${PYTHON_CMD} \
		${LOCALBASE}/bin/node ${WRKSRC}/backend/node_modules/node-gyp/bin/node-gyp.js \
		rebuild --release --nodedir=${LOCALBASE}
.endfor
	cd ${WRKSRC}/frontend && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node \
		${FILESDIR}/locale-compile.mjs src/locale/src src/locale/lang
	cd ${WRKSRC}/frontend && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node node_modules/typescript/bin/tsc
	cd ${WRKSRC}/frontend && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node node_modules/vite/bin/vite.js build

post-build:
.for m in ${NPM_ADDONS}
	cd ${WRKSRC}/backend/node_modules/${m} && \
		${RM} -r deps prebuilds src binding.gyp build/Makefile build/config.gypi \
		build/*.mk build/Release/.deps build/Release/obj* build/Release/*.a \
		build/Release/test_extension.node build/Release/node-addon-api \
		build/binding.Makefile build/deps node-addon-api
.endfor
	${RM} -r ${WRKSRC}/backend/node_modules/bare-*/prebuilds
	${RM} -r ${WRKSRC}/backend/test ${WRKSRC}/backend/scripts/install-certbot-plugins
	cd ${WRKSRC}/backend && ${RM} .gitignore biome.json nodemon.json \
		config/sqlite-test-db.json yarn.lock
	${FIND} ${WRKSRC}/backend -name '*.orig' -delete
	${FIND} ${WRKSRC}/backend/node_modules/node-gyp -name __pycache__ -type d \
		-exec ${RM} -r {} +

do-install:
	@${MKDIR} ${STAGEDIR}${WWWDIR}/html ${STAGEDIR}${ETCDIR}/conf.d/include
	cd ${WRKSRC}/backend && ${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR}
	cd ${WRKSRC}/frontend && ${COPYTREE_SHARE} dist ${STAGEDIR}${WWWDIR}
	${MV} ${STAGEDIR}${WWWDIR}/dist ${STAGEDIR}${WWWDIR}/frontend
	${INSTALL_DATA} ${WRKSRC}/docker/rootfs/var/www/html/index.html ${STAGEDIR}${WWWDIR}/html
	${FIND} ${STAGEDIR}${WWWDIR}/node_modules -name '*.node' -exec ${STRIP_CMD} {} +
	cd ${WRKSRC}/docker/rootfs/etc/nginx && \
		${INSTALL_DATA} nginx.conf mime.types ${STAGEDIR}${ETCDIR} && \
		${INSTALL_DATA} conf.d/default.conf conf.d/production.conf.template ${STAGEDIR}${ETCDIR}/conf.d && \
		${INSTALL_DATA} conf.d/include/*.conf ${STAGEDIR}${ETCDIR}/conf.d/include
	${MV} ${STAGEDIR}${ETCDIR}/conf.d/include/ip_ranges.conf \
		${STAGEDIR}${ETCDIR}/conf.d/include/ip_ranges.conf.sample
	${INSTALL_DATA} ${WRKSRC}/docker/rootfs/etc/letsencrypt.ini ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${WRKDIR}/newsyslog.conf ${STAGEDIR}${ETCDIR}/newsyslog.conf.sample
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/cron.d
	${INSTALL_DATA} ${WRKDIR}/nginx-proxy-manager.cron \
		${STAGEDIR}${PREFIX}/etc/cron.d/nginx-proxy-manager
	${INSTALL_SCRIPT} ${WRKDIR}/nginx-proxy-manager-logrotate ${STAGEDIR}${PREFIX}/libexec
	@${MKDIR} ${STAGEDIR}${NPM_DATADIR} ${STAGEDIR}${NPM_LOGDIR}

.include <bsd.port.mk>
