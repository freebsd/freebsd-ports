PORTNAME=	dart-sass
DISTVERSION=	1.109.0
CATEGORIES=	textproc
MASTER_SITES=	https://pub.dev/api/archives/
DISTNAME=	sass-${DISTVERSION}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX} \
		${DART_PUBS:S/$/${EXTRACT_SUFX}/}
# pub.dev archives are immutable per name and version, so they can be
# shared between Dart ports.
DIST_SUBDIR=	dart-pub

MAINTAINER=	patrick@crandol.com
COMMENT=	Primary implementation of Sass, compiled to a native executable
WWW=		https://sass-lang.com/dart-sass/

# Dart Sass is MIT. The executable also contains the Dart packages it
# depends on (BSD3CLAUSE, MIT, and APACHE20 for cli_pkg and retry) and the
# Dart runtime with the third-party code it links: BoringSSL (APACHE20),
# ICU (Unicode-3.0) and zlib.
LICENSE=	APACHE20 BSD3CLAUSE MIT Unicode-3.0 ZLIB
LICENSE_COMB=	multi
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	dart:lang/dart

CONFLICTS_INSTALL=	rubygem-sass # bin/sass

# The pub.dev archive is used rather than the GitHub tarball because it
# includes the generated protocol buffer code for --embedded, which would
# otherwise need buf and protoc_plugin to build.
#
# The embedded protocol version is read from spec/EMBEDDED_PROTOCOL_VERSION
# in the sass/sass repository, at the revision that the upstream Homebrew
# formula (sass/homebrew-sass, Formula/sass.rb) pins for this release.
SASS_PROTOCOL_VERSION=	3.4.0

PUB_CACHE=	${WRKDIR}/pub-cache
DART_ENV=	HOME=${WRKDIR} PUB_CACHE=${PUB_CACHE} \
		PUB_ENVIRONMENT=freebsd-ports
DART_CMD=	${SETENV} ${DART_ENV} ${LOCALBASE}/bin/dart \
		--suppress-analytics

# Stripping would corrupt the AOT snapshot appended to the executable.
STRIP=

# The sass-embedded npm package runs the compiler from a per-platform
# package, sass-embedded-<os>-<arch>, which upstream doesn't publish for
# FreeBSD; without it, every compilation fails ("sass --embedded is
# unavailable in pure JS mode"). Install a stand-in that points at the
# native sass. Ports that build with sass-embedded can add NPM_SHIM_DIR to
# NODE_PATH or link the package into their node_modules.
NPM_SHIM_DIR=	${DATADIR}/node_modules
NPM_ARCH=	${ARCH:S/aarch64/arm64/:S/amd64/x64/}
NPM_SHIM=	sass-embedded-freebsd-${NPM_ARCH}

PLIST_FILES=	${NPM_SHIM_DIR:S,^${PREFIX}/,,}/${NPM_SHIM}/dart-sass/sass \
		${NPM_SHIM_DIR:S,^${PREFIX}/,,}/${NPM_SHIM}/package.json \
		bin/sass

.include "${.CURDIR}/Makefile.pubs"

# pub.dev archives have no top-level directory. Each dependency is unpacked
# where pub would have put it, with the hash pub would have recorded (bare
# hex, no newline), so that pub get --offline --enforce-lockfile can verify
# it.
do-extract:
	@${MKDIR} ${WRKSRC} ${PUB_CACHE}/hosted/pub.dev \
		${PUB_CACHE}/hosted-hashes/pub.dev
	@${TAR} -xf ${DISTDIR}/${DIST_SUBDIR}/${DISTNAME}${EXTRACT_SUFX} \
		-C ${WRKSRC}
.for p in ${DART_PUBS}
	@${MKDIR} ${PUB_CACHE}/hosted/pub.dev/${p}
	@${TAR} -xf ${DISTDIR}/${DIST_SUBDIR}/${p}${EXTRACT_SUFX} \
		-C ${PUB_CACHE}/hosted/pub.dev/${p}
	@${PRINTF} %s \
		$$(${SHA256} -q ${DISTDIR}/${DIST_SUBDIR}/${p}${EXTRACT_SUFX}) \
		> ${PUB_CACHE}/hosted-hashes/pub.dev/${p}.sha256
.endfor

# The development dependencies (analyzer, dartdoc, test, ...) are only used
# for upstream's own tooling. Dropping them shrinks the dependency set, and
# files/pubspec.lock is resolved against the result.
post-patch:
	@${REINPLACE_CMD} '/^dev_dependencies:/,$$d' ${WRKSRC}/pubspec.yaml
	${CP} ${FILESDIR}/pubspec.lock ${WRKSRC}/pubspec.lock

do-build:
	cd ${WRKSRC} && ${DART_CMD} pub get --offline --enforce-lockfile
	cd ${WRKSRC} && ${DART_CMD} compile exe \
		-Dversion=${DISTVERSION} \
		-Dcompiler-version=${DISTVERSION} \
		-Dprotocol-version=${SASS_PROTOCOL_VERSION} \
		-o ${WRKDIR}/sass bin/sass.dart

do-install:
	${INSTALL_PROGRAM} ${WRKDIR}/sass ${STAGEDIR}${PREFIX}/bin/sass
	${MKDIR} ${STAGEDIR}${NPM_SHIM_DIR}/${NPM_SHIM}/dart-sass
	${PRINTF} '{\n  "name": "%s",\n  "version": "%s",\n  "os": ["freebsd"],\n  "cpu": ["%s"]\n}\n' \
		${NPM_SHIM} ${DISTVERSION} ${NPM_ARCH} > ${STAGEDIR}${NPM_SHIM_DIR}/${NPM_SHIM}/package.json
	${RLN} ${STAGEDIR}${PREFIX}/bin/sass \
		${STAGEDIR}${NPM_SHIM_DIR}/${NPM_SHIM}/dart-sass/sass

do-test:
	@${PRINTF} '$$x: 2px;\n.a { b: $$x * 2; .c { d: e; } }\n' | \
		${STAGEDIR}${PREFIX}/bin/sass --stdin --style=compressed
	@${STAGEDIR}${PREFIX}/bin/sass --version
	@${STAGEDIR}${PREFIX}/bin/sass --embedded --version
	@${STAGEDIR}${NPM_SHIM_DIR}/${NPM_SHIM}/dart-sass/sass --version

# Maintainer target, like cargo-crates: resolve the dependencies of the
# release afresh (this needs network access and lang/dart installed) and
# regenerate files/pubspec.lock and Makefile.pubs. To update the port, set
# DISTVERSION and SASS_PROTOCOL_VERSION, then run make makesum, make
# pub-deps and make makesum again, as three commands (one make reads
# Makefile.pubs only once).
pub-deps: patch
	${RM} ${WRKSRC}/pubspec.lock
	cd ${WRKSRC} && ${DART_CMD} pub get
	${CP} ${WRKSRC}/pubspec.lock ${FILESDIR}/pubspec.lock
	${AWK} -f ${FILESDIR}/pub-deps.awk ${FILESDIR}/pubspec.lock \
		> ${.CURDIR}/Makefile.pubs

.include <bsd.port.mk>
