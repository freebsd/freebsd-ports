PORTNAME=	evcc
DISTVERSION=	0.321.1
CATEGORIES=	www
MASTER_SITES=	LOCAL/mfechner/${PORTNAME}/:npmcache
DISTFILES=	${PORTNAME}-npm-cache-${DISTVERSION}${EXTRACT_SUFX}:npmcache

# The npm dependency set is unchanged since 0.321.0 (package.json,
# package-lock.json and vite.config.ts are byte-identical), so this
# cache was regenerated with the same host toolchain instead of
# reusing the 0.321.0 tarball.

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Extensible EV Charge Controller
WWW=		https://evcc.io/ \
		https://github.com/evcc-io/evcc

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	Npm cache only for amd64 generated (rolldown freebsd-x64 binding)

# evcc 0.321.1 ships a vite-plus based build (vite-plus 1.8.0), but plain
# vite 8 is used instead
# (see patch-package.json / patch-vite.config.ts).  vite 8 publishes official
# FreeBSD x64 native bindings (rolldown/lightningcss) as npm optional
# packages, so they are pulled in by the npm cache and no devel/vite-plus
# port is required.  On systems where the native rolldown binding cannot be
# loaded (14.x lacks the libutil it links against), the build transparently
# falls back to the @rolldown/binding-wasm32-wasi package; patch-package.json
# pins it as a devDependency and @emnapi/* to the matching 2.0.0-beta.2 set,
# so npm ci installs it instead of silently skipping the optional dep.
USES=		gmake go:1.27+,modules,no_targets nodejs:build npm:npm,build tar:zstd

# Find here: https://github.com/evcc-io/evcc/releases
_SHA=		146bfe29bfa9a84600c400b27c385b7ce1433fff

USE_GITHUB=	yes
GH_ACCOUNT=	evcc-io
USE_RC_SUBR=	${PORTNAME}
GO_MOD_DIST=	github
GO_MODULE=	github.com/evcc-io/evccmain

MAKE_ENV=	npm_config_offline=true TAG_NAME=${DISTVERSION} SHA=${_SHA}

# parallel build failed in my tests, so disable it here
MAKE_JOBS_UNSAFE=yes
# Build the Go binary only; the UI (dist/) is built in pre-build with plain
# vite.  0.321.1 upstream "default"/"ui" targets require the vite-plus "vp"
# CLI, so we bypass them.
ALL_TARGET=	build

USERS=		evcc
GROUPS=		evcc

PLIST_FILES=	bin/${PORTNAME}

pre-build:
	# install node deps offline from the .npm cache distfile (extracted to
	# ${WRKDIR}/.npm; the framework sets HOME=${WRKDIR} so it is npm's default
	# cache).  The lockfile was generated with "npm install --force" (see
	# _npm-cache) so a plain "npm ci" resolves without peer warnings.
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} npm ci
	# build the UI (dist/) with plain vite; "npm run build" -> "vite build"
	# (vite 8 uses the FreeBSD x64 native rolldown binding, or the WASM
	# binding fallback where the native one cannot be loaded).
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} npm run build

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/evcc ${STAGEDIR}${PREFIX}/bin

# to update the port
# update version and _SHA
# comment DISTFILES
# make makesum
# make clean extract do-patch
# cd work/evcc-*
# npm install --force
# (for maintainer) helper target to generate the .npm cache tarball
# (underscore prefix: not a standard ports target; portclippy ignores it)
_npm-cache: patch
	@cd ${WRKDIR} && ${RM} -r .npm
	# --force resolves the (unpinned) storybook/react peer deps into the
	# lockfile so the offline "npm ci" in pre-build works without peer
	# warnings.  Must run online: the cache needs the full
	# @rolldown/binding-wasm32-wasi closure (@emnapi/*, @napi-rs/wasm-runtime)
	# for the WASM fallback build path.
	@cd ${WRKSRC} && ${SETENV} HOME=${WRKDIR} npm install --force
	@cd ${WRKDIR} \
		&& ${TAR} -c --zstd -f ${PORTNAME}-npm-cache-${DISTVERSION}${EXTRACT_SUFX} .npm \
		&& ${ECHO} "Copy locally: cp ${WRKDIR}/${PORTNAME}-npm-cache-${DISTVERSION}${EXTRACT_SUFX} ../../distfiles/go/www_evcc/evcc-io-evcc-${DISTVERSION}_GH0/" \
		&& ${ECHO} "Please upload the file: scp ${WRKDIR}/${PORTNAME}-npm-cache-${DISTVERSION}${EXTRACT_SUFX} mfechner@freefall.freebsd.org:public_distfiles/${PORTNAME}/"
# cd ../..
# make makepatch
# make clean
# make _npm-cache
# uncomment DISTFILES
# make makesum

.include <bsd.port.mk>
