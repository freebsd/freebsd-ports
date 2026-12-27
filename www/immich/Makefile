PORTNAME=	immich
DISTVERSIONPREFIX=	v
DISTVERSION=	4.0.1
CATEGORIES=	www
MASTER_SITES=	https://github.com/joneum/FreeBSD-Immich/releases/download/v${BUILDKIT_VERSION}/:buildkit
DISTFILES=	immich-freebsd-buildkit-${BUILDKIT_VERSION}${EXTRACT_SUFX}:buildkit

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	High performance self-hosted photo and video management solution
WWW=		https://immich.app/

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	rolldown provides no FreeBSD/arm64 binding

BUILD_DEPENDS=	${LOCALBASE}/bin/npm:www/npm-node26 \
		nasm:devel/nasm
LIB_DEPENDS=	libvips.so:graphics/vips
RUN_DEPENDS=	${LOCALBASE}/bin/gzip:archivers/gzip \
		exiftool:graphics/p5-Image-ExifTool \
		${LOCALBASE}/bin/jellyfin-ffmpeg8:multimedia/jellyfin-ffmpeg

USES=		cargo cpe gettext-runtime gmake gnome nodejs:26,build,run \
		pgsql:14+ pkgconfig python:build
CPE_VENDOR=	futo
WANT_PGSQL=	client

USE_GNOME=	glib20

USE_GITHUB=	yes
GH_ACCOUNT=	immich-app
GH_TUPLE=	immich-app:walkrs:walkrs-v${WALKRS_VERSION}:walkrs

CARGO_SRC_SUBDIR=	native

USE_RC_SUBR=	immich_server

# The buildkit distfile carries the pnpm store, the pnpm tarball, the
# geodata and the core plugin, so that the build needs no network. It is
# made by unpacking the release tarball and running, with the pnpm version
# from packageManager in package.json:
#   pnpm install --frozen-lockfile --ignore-scripts --store-dir <kit>/pnpm-store
#   cd <kit> && npm pack pnpm@<version> @pnpm/exe.freebsd-x64@<version>
# plus the geodata files from geonames.org and natural-earth-vector, and
# the immich-plugin-core payload from the upstream container image.
BUILDKIT=	${WRKDIR}/immich-freebsd-buildkit-${BUILDKIT_VERSION}
BUILDKIT_VERSION=	${DISTVERSION}
PNPM=		${WRKDIR}/pnpm-prefix/pnpm
PNPM_VERSION=	12.26.0
NATIVE_CORE=	@immich+native-core@file+native+crates+native_core_node
WALKRS_VERSION=	0.0.17
WALKRS_WRKSRC=	${WRKDIR}/walkrs-walkrs-v${WALKRS_VERSION}
WALKRS_DIST=	${WWWDIR}/server/node_modules/.pnpm/@immich+walkrs@${WALKRS_VERSION}/node_modules/@immich/walkrs/dist
PLUGIN_SDK=	@immich+plugin-sdk@file+packages+plugin-sdk

MAKE_ENV=	CI=1 \
		COREPACK_ENABLE_STRICT=0 \
		HOME=${WRKDIR} \
		NODE_OPTIONS=--max-old-space-size=4096 \
		npm_config_build_from_source=true \
		npm_config_nodedir=${LOCALBASE} \
		npm_config_python=${PYTHON_CMD} \
		PYTHON=${PYTHON_CMD} \
		SHARP_FORCE_GLOBAL_LIBVIPS=1

SUB_FILES=	immich-admin pkg-message
SUB_LIST=	NODE=${LOCALBASE}/bin/node
NODE_ARCH=	${ARCH:S/aarch64/arm64/:S/amd64/x64/}
PLIST_SUB=	NODE_ARCH=${NODE_ARCH}

USERS=		immich
GROUPS=		immich

post-patch:
	@${REINPLACE_CMD} -e 's|/usr/lib/postgresql/[^/]*/bin/|${LOCALBASE}/bin/|' \
		${WRKSRC}/server/src/services/database-backup.service.ts
	@cd ${WALKRS_WRKSRC} && ${PATCH} -s -p0 \
		< ${FILESDIR}/extra-patch-walkrs-src_walk__ordered.rs

pre-build:
	@${MKDIR} ${WRKDIR}/pnpm-prefix
	@${TAR} -xf ${BUILDKIT}/pnpm-exe.freebsd-x64-${PNPM_VERSION}.tgz \
		-C ${WRKDIR}/pnpm-prefix --strip-components 1 package/pnpm

do-build:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		${PNPM} install --offline --frozen-lockfile --ignore-scripts \
		--store-dir ${BUILDKIT}/pnpm-store
	@for d in ${WRKSRC}/node_modules/.pnpm/sharp@*/node_modules/sharp; do \
		(cd $$d && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node install/build.js) \
		|| exit 1; \
	done
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		${PNPM} rebuild --offline
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${CARGO_ENV} \
		${PNPM} --filter @immich/native-core build
	@${MKDIR} ${WALKRS_WRKSRC}/.cargo
	@${CP} ${CARGO_DOT_DIR}/config.toml ${WALKRS_WRKSRC}/.cargo/
	cd ${WALKRS_WRKSRC} && ${SETENV} ${MAKE_ENV} ${CARGO_ENV} \
		${CARGO} build --release --offline
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		${PNPM} --filter @immich/plugin-sdk --filter @immich/sdk \
		--filter immich build
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		${PNPM} --filter immich-web build
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		${PNPM} --store-dir ${BUILDKIT}/pnpm-store --filter immich \
		--prod --no-optional deploy ${WRKDIR}/server-pruned

do-install:
	${INSTALL_SCRIPT} ${WRKDIR}/immich-admin ${STAGEDIR}${PREFIX}/bin/
	${INSTALL_DATA} ${FILESDIR}/immich.env.sample ${STAGEDIR}${PREFIX}/etc/
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d
	${INSTALL_DATA} ${FILESDIR}/newsyslog-immich.conf \
		${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d/immich.conf
	${MKDIR} ${STAGEDIR}${WWWDIR}/server \
		${STAGEDIR}${WWWDIR}/build-data/www \
		${STAGEDIR}${WWWDIR}/build-data/geodata \
		${STAGEDIR}${WWWDIR}/build-data/plugins/immich-plugin-core
	cd ${WRKDIR}/server-pruned && ${PAX} -rw . ${STAGEDIR}${WWWDIR}/server
	cd ${WRKSRC}/web/build && ${PAX} -rw . ${STAGEDIR}${WWWDIR}/build-data/www
	cd ${BUILDKIT}/geodata && ${PAX} -rw . ${STAGEDIR}${WWWDIR}/build-data/geodata
	cd ${BUILDKIT}/plugins/immich-plugin-core && ${PAX} -rw . \
		${STAGEDIR}${WWWDIR}/build-data/plugins/immich-plugin-core
	${MKDIR} ${STAGEDIR}/var/db/immich ${STAGEDIR}/var/log/immich

post-install:
	@${FIND} ${STAGEDIR}${WWWDIR}/server/node_modules -type f \
		\( -name "*.sh" -o -name "*.py" -o -name build_tag_lookup \
		-o -name validate \) -exec ${CHMOD} a-x {} +
	@${FIND} ${STAGEDIR}${WWWDIR}/server -type d \
		\( -name .tmp -o -name .deps -o -name nothing \
		-o -name __pycache__ \) \
		-exec ${RM} -r {} + 2>/dev/null || ${TRUE}
	@${FIND} ${STAGEDIR}${WWWDIR}/server -type f \
		\( -name "*.map" -o -name "*.d.ts" \) -delete
	@${FIND} ${STAGEDIR}${WWWDIR}/server -type d \
		\( -name test -o -name tests -o -name __tests__ \
		-o -name coverage \) -exec ${RM} -r {} + 2>/dev/null || ${TRUE}
	@${FIND} ${STAGEDIR}${WWWDIR}/server -type d -empty -delete
	@${PRINTF} '#!/bin/sh\nexec ${PREFIX}/bin/immich-admin "$$@"\n' \
		> ${STAGEDIR}${WWWDIR}/server/bin/immich-admin
	@cd ${STAGEDIR}${WWWDIR}/server/node_modules && \
		old=$$(cd .pnpm && ${ECHO_CMD} @immich+native-core@file++++*) && \
		${MV} .pnpm/$${old} .pnpm/${NATIVE_CORE} && \
		${LN} -shf ../.pnpm/${NATIVE_CORE}/node_modules/@immich/native-core \
			@immich/native-core && \
		if ${TEST} -f .package-map.json; then \
			${SED} -i "" -e "s,$${old},${NATIVE_CORE},g" \
				.package-map.json; \
		fi
	@cd ${STAGEDIR}${WWWDIR}/server/node_modules && \
		old=$$(cd .pnpm && ${ECHO_CMD} @immich+plugin-sdk@file++++*) && \
		${MV} .pnpm/$${old} .pnpm/${PLUGIN_SDK} && \
		${LN} -shf ../.pnpm/${PLUGIN_SDK}/node_modules/@immich/plugin-sdk \
			@immich/plugin-sdk && \
		for f in .bin/plugin-sdk .package-map.json; do \
			${TEST} -f $$f || continue; \
			${SED} -i "" -e "s,$${old},${PLUGIN_SDK},g" \
				-e "s,${WRKDIR}/server-pruned,${WWWDIR}/server,g" \
				$$f; \
		done
	@${RM} ${STAGEDIR}${WALKRS_DIST}/walkrs.darwin-arm64.node \
		${STAGEDIR}${WALKRS_DIST}/walkrs.linux-arm64-gnu.node \
		${STAGEDIR}${WALKRS_DIST}/walkrs.linux-x64-gnu.node
	${INSTALL_LIB} ${CARGO_TARGET_DIR}/release/libwalkrs.so \
		${STAGEDIR}${WALKRS_DIST}/walkrs.freebsd-${NODE_ARCH}.node
	@cd ${STAGEDIR}${PREFIX} && ${FIND} ${WWWDIR_REL}/build-data/www/_app/immutable \
		-type f | ${SORT} >> ${TMPPLIST}

.include <bsd.port.mk>
