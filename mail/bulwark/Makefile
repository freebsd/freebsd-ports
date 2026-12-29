PORTNAME=	bulwark
DISTVERSION=	1.26.3
CATEGORIES=	mail www
MASTER_SITES=	https://registry.npmjs.org/@esbuild/freebsd-arm64/-/freebsd-arm64-${_ESBUILD_VER}.tgz?dummy=/:esbuild
DISTFILES=	esbuild-freebsd-arm64-${_ESBUILD_VER}.tgz:esbuild

MAINTAINER=	jsi@jules.de
COMMENT=	Self-hosted JMAP webmail for Stalwart Mail Server
WWW=		https://bulwarkmail.org/

LICENSE=	AGPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64 powerpc64 powerpc64le
ONLY_FOR_ARCHS_REASON=	Tailwind CSS has native modules for these architectures only

BUILD_DEPENDS=	${BUILD_DEPENDS_${ARCH}}

USES=		cpe gmake nodejs:26,build,run npm:npm python:build
CPE_VENDOR=	bulwarkmail
CPE_PRODUCT=	webmail
USE_GITHUB=	yes
GH_ACCOUNT=	bulwarkmail
GH_PROJECT=	webmail
USE_RC_SUBR=	bulwark

# The node modules archive is made by the framework at fetch time from the
# lockfiles in files/packagejsons: the upstream package.json and
# package-lock.json, and files/packagejsons/freebsd with the SWC WebAssembly
# bindings (Next.js has no native SWC for FreeBSD) and the font that
# next/font/google would download at build time. Update the upstream files
# and the @next/swc-wasm-nodejs version (same as next) on every update.
# The archive is fetched for x64 on every architecture, so that it has one
# checksum: the native modules of the build are made below for each.
NPM_FETCH_FLAGS+=	--cpu x64

# The native modules Tailwind CSS needs at build time (Tailwind oxide and
# lightningcss) have FreeBSD binaries for x64 only, which are in the
# archive. On the other architectures they are taken from www/tailwindcss4,
# which builds them from source; its major and minor Tailwind version must
# match the one in the upstream package-lock.json, and it needs the same
# Node.js version (node24 and node26 conflict).
# @parcel/watcher, which next-intl loads, is built with node-gyp, and so is
# sharp on powerpc64 against graphics/vips: its WebAssembly build is
# little-endian only. esbuild has binaries for both, the aarch64 one is not
# in the x64 archive; powerpc64* use esbuild-wasm.
BUILD_DEPENDS_aarch64=	tailwindcss:www/tailwindcss4
BUILD_DEPENDS_powerpc64=	${BUILD_DEPENDS_aarch64}
BUILD_DEPENDS_powerpc64le=	${BUILD_DEPENDS_aarch64}

_ESBUILD_VER=	0.28.2

# Commit of the release tag, shown in the About screen
BULWARK_COMMIT=	6dd9060

MAKE_ENV=	BULWARK_BUILD_SEED=${DISTVERSION} \
		GIT_COMMIT=${BULWARK_COMMIT} \
		HOME=${WRKDIR} \
		NEXT_IGNORE_INCORRECT_LOCKFILE=1 \
		NEXT_TELEMETRY_DISABLED=1 \
		NEXT_TEST_WASM_DIR=${WRKSRC}/node_modules/@next/swc-wasm-nodejs \
		NODE_OPTIONS=--max-old-space-size=8192 \
		npm_config_python=${PYTHON_CMD}

SUB_FILES=	pkg-message
SUB_LIST=	CACHEDIR=${BULWARK_CACHEDIR} \
		DBDIR=${BULWARK_DBDIR} \
		GROUP=${WWWGRP} \
		USER=${WWWOWN}

BULWARK_CACHEDIR?=	/var/cache/${PORTNAME}
BULWARK_DBDIR?=		/var/db/${PORTNAME}

_NODE_ARCH=	${ARCH:S/aarch64/arm64/:S/amd64/x64/:C/powerpc64.*/ppc64/}
_NODE_GYP=	${LOCALBASE}/lib/node_modules/npm/node_modules/node-gyp/bin/node-gyp.js
_GYP_DIRS=	@parcel/watcher
_UNTRACED=	@emnapi @img
_MODULES=	${WRKSRC}/node_modules
_STANDALONE=	${WRKSRC}/.next/standalone
_TW_ASSETS=	${LOCALBASE}/lib/tailwindcss4
# data and cache directories, each with its mode (written out: a :U
# default does not work on .for variables)
_DATA_DIRS=	${BULWARK_CACHEDIR}:750 ${BULWARK_DBDIR}:750 \
		${BULWARK_DBDIR}/admin:750 ${BULWARK_DBDIR}/admin-state:750 \
		${BULWARK_DBDIR}/license:750 ${BULWARK_DBDIR}/plugin-secrets:700 \
		${BULWARK_DBDIR}/settings:750 ${BULWARK_DBDIR}/telemetry:750 \
		${BULWARK_DBDIR}/version-check:750

.include <bsd.port.options.mk>

.if ${ARCH:Mpowerpc64*}
MASTER_SITES+=	https://registry.npmjs.org/esbuild-wasm/-/:esbuildwasm
DISTFILES+=	esbuild-wasm-${_ESBUILD_VER}.tgz:esbuildwasm
EXTRACT_ONLY=	${_DISTFILES:Nesbuild-wasm-*}
_UNTRACED+=	esbuild
.endif

.if ${ARCH} == powerpc64
LIB_DEPENDS+=	libvips-cpp.so:graphics/vips
USES+=		pkgconfig
_GYP_DIRS+=	sharp/src
.endif

post-extract:
	@${MKDIR} ${_MODULES}/@next ${_MODULES}/@fontsource-variable
	${MV} ${WRKSRC}/freebsd/node_modules/@next/swc-wasm-nodejs \
		${_MODULES}/@next/
	${MV} ${WRKSRC}/freebsd/node_modules/@fontsource-variable/* \
		${_MODULES}/@fontsource-variable/
	@${RM} -r ${WRKSRC}/freebsd
	${MV} ${WRKDIR}/package ${_MODULES}/@esbuild/freebsd-arm64
# next-intl's plugin loads @swc/core, which has no FreeBSD binding, but
# uses it only for its message extractor, which Bulwark does not enable
	${PRINTF} 'exports.transform = () => { throw new Error("@swc/core is not available on FreeBSD") };\n' \
		> ${_MODULES}/next-intl/node_modules/@swc/core/index.js
# the prebuilt x64 module gives way to the one built from source
	@${RM} -r ${_MODULES}/@parcel/watcher-freebsd-x64
.if ${ARCH:Mpowerpc64*}
	@${RM} -r ${_MODULES}/esbuild
	@${MKDIR} ${_MODULES}/esbuild
	${TAR} -xf ${DISTDIR}/esbuild-wasm-${_ESBUILD_VER}.tgz \
		-C ${_MODULES}/esbuild --strip-components 1
.endif

post-patch:
	${INSTALL_DATA} ${FILESDIR}/freebsd-fonts.css ${WRKSRC}/app/
# The sample is installed as bulwark.env too, where the placeholder
# JMAP_SERVER_URL would turn the setup wizard off
	@${REINPLACE_CMD} -e 's|^JMAP_SERVER_URL=|# JMAP_SERVER_URL=|' \
		${WRKSRC}/.env.example
# As in the upstream Dockerfile: the mock JMAP server accepts any password
# and is for development only, and next build type-checks the unit tests,
# some of which import it.
	@${RM} -r ${WRKSRC}/app/api/dev-jmap
	@cd ${WRKSRC} && ${FIND} . -path ./node_modules -prune -o \
		\( -name __tests__ -o -name "*.test.ts" -o -name "*.test.tsx" \) \
		-prune -exec ${RM} -r {} +
.if ${ARCH:Mpowerpc64*}
	@${REINPLACE_CMD} -e '/Unsupported architecture on FreeBSD/s|loadErrors\.push(.*)|return require(`./tailwindcss-oxide.freebsd-$${process.arch}.node`)|' \
		${_MODULES}/@tailwindcss/oxide/index.js
.endif

pre-build:
# Tailwind oxide and lightningcss on aarch64 and powerpc64*, from
# www/tailwindcss4, which installs them as native/<name>.node without
# version information of their own; Tailwind's version stands for both.
# Their loaders try a binary next to their own code first. They do not
# share a directory: oxide is @tailwindcss/oxide, lightningcss is its own
# package, and the .node file is named after the package.
# @tailwindcss/node may pin a copy of lightningcss of its own; that copy is
# removed, so that Tailwind uses the top-level one, which upstream keeps in
# step with newer Tailwind releases such as the one in www/tailwindcss4.
.if ${ARCH} != amd64
	@v=$$(${LOCALBASE}/bin/node -p 'require("${_MODULES}/@tailwindcss/oxide/package.json").version'); \
	t=$$(${LOCALBASE}/bin/node -p 'require("${_TW_ASSETS}/node_modules/tailwindcss/package.json").version'); \
	if [ "$${v%.*}" != "$${t%.*}" ]; then \
		${ECHO_MSG} "===> Tailwind CSS is $$v, but www/tailwindcss4 has $$t"; \
		${FALSE}; \
	fi
.for m in @tailwindcss/oxide:oxide:tailwindcss-oxide lightningcss:lightningcss:lightningcss
	${INSTALL_LIB} ${_TW_ASSETS}/native/${m:C/^[^:]*://:C/:.*//}.node \
		${_MODULES}/${m:C/:.*//}/${m:C/.*://}.freebsd-${_NODE_ARCH}.node
.endfor
	@${RM} -r ${_MODULES}/@tailwindcss/node/node_modules/lightningcss
.endif
# @parcel/watcher falls back to build/Release/watcher.node; gmake chokes on
# the MAKEFLAGS of make(1)
.for d in ${_GYP_DIRS}
	cd ${_MODULES}/${d} && ${SETENV} -u MAKEFLAGS -u MFLAGS \
		${MAKE_ENV} ${LOCALBASE}/bin/node ${_NODE_GYP} rebuild --release \
		--nodedir=${LOCALBASE}
.endfor

do-build:
.for s in copy-pdfjs-data build-pst-worker build-store-worker \
	build-plugin-sandbox
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node \
		scripts/${s}.mjs
.endfor
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node \
		node_modules/next/dist/bin/next build --webpack
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node \
		scripts/standalone-guard.mjs
# sharp loads its FreeBSD (WebAssembly) build, and esbuild-wasm its
# WebAssembly module, at run time by a name the output file tracing may not
# follow
.for d in ${_UNTRACED}
	if [ -d ${_MODULES}/${d} ]; then \
		cd ${_MODULES} && ${COPYTREE_SHARE} ${d} ${_STANDALONE}/node_modules; \
	fi
.endfor
	@${RM} -r ${_STANDALONE}/.next/cache ${_STANDALONE}/data

do-install:
	@${MKDIR} ${STAGEDIR}${WWWDIR}/.next ${STAGEDIR}${WWWDIR}/public \
		${STAGEDIR}${ETCDIR}
.for d in ${_DATA_DIRS}
	@${MKDIR} ${STAGEDIR}${d:C/:.*//}
.endfor
	cd ${_STANDALONE} && ${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR}
	cd ${WRKSRC}/.next && ${COPYTREE_SHARE} static ${STAGEDIR}${WWWDIR}/.next
	cd ${WRKSRC}/public && ${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR}/public
	${LN} -s ${BULWARK_DBDIR} ${STAGEDIR}${WWWDIR}/data
	${LN} -s ${BULWARK_CACHEDIR} ${STAGEDIR}${WWWDIR}/.next/cache
	${INSTALL_DATA} ${WRKSRC}/.env.example \
		${STAGEDIR}${ETCDIR}/bulwark.env.sample

post-install:
	@${FIND} ${STAGEDIR}${WWWDIR} -type f -name "*.map" -delete
.if ${ARCH} == powerpc64
	${STRIP_CMD} ${STAGEDIR}${WWWDIR}/node_modules/sharp/src/build/Release/*.node
.endif
	@${FIND} ${STAGEDIR}${WWWDIR} -type d -empty -delete
	@cd ${STAGEDIR}${PREFIX} && ${FIND} ${WWWDIR_REL} \
		\( -type f -or -type l \) | ${SORT} >> ${TMPPLIST}
	@${ECHO_CMD} "@sample(root,${WWWGRP},640) ${ETCDIR_REL}/bulwark.env.sample" \
		>> ${TMPPLIST}
# data and cache directories, each with its mode
.for d in ${_DATA_DIRS}
	@${ECHO_CMD} "@dir(${WWWOWN},${WWWGRP},${d:C/.*://}) ${d:C/:.*//}" >> ${TMPPLIST}
.endfor

.include <bsd.port.mk>
