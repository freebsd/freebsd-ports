PORTNAME=	oh-my-pi
DISTVERSIONPREFIX=	v
DISTVERSION=	19.9.1
CATEGORIES=	misc devel
DISTFILES=	${NPM_DISTFILE}

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Coding agent for the terminal with a built-in shell
WWW=		https://omp.sh/ \
		https://github.com/can1357/oh-my-pi

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	requires lang/bun

FETCH_DEPENDS=	jq:textproc/jq \
		npm:www/npm \
		${LOCALBASE}/share/certs/ca-root-nss.crt:security/ca_root_nss
BUILD_DEPENDS=	bun:lang/bun \
		cmake:devel/cmake-core
LIB_DEPENDS=	libonig.so:devel/oniguruma \
		libpcre2-8.so:devel/pcre2 \
		libzstd.so:archivers/zstd
RUN_DEPENDS=	bun:lang/bun \
		git:devel/git

USES=		cargo pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	can1357

CARGO_BUILD_ARGS=	--ignore-rust-version --package omp-natives
CARGO_ENV=	CARGO_INCREMENTAL=0 \
		RUSTC_BOOTSTRAP=1
CARGO_INSTALL=	no

PLIST_FILES=	bin/omp

APPDIR=		${PREFIX}/lib/${PORTNAME}
ADDON=		${CARGO_TARGET_DIR}/release/libpi_natives.so
ADDON_ARCH=	${ARCH:S/aarch64/arm64/:S/amd64/x64/}
NPM_DISTFILE=	${PORTNAME}-npm-${DISTVERSION}${EXTRACT_SUFX}
NPM_PACKAGE=	@oh-my-pi/pi-coding-agent
NPM_WRKSRC=	${WRKDIR}/pi-coding-agent-${DISTVERSION}/node_modules

pre-fetch:
	@if ! [ -f ${DISTDIR}/${NPM_DISTFILE} ]; then \
		${SETENV} TMPDIR=${WRKDIR} LOCALBASE=${LOCALBASE} \
			${PORTSDIR}/Tools/scripts/npmjs-fetch-with-dependencies.sh \
			${NPM_PACKAGE} ${DISTVERSION} \
			${FILESDIR}/package-lock.json \
			${DISTDIR}/${NPM_DISTFILE}; \
	fi

post-patch:
	@${RM} ${WRKSRC}/.cargo/config.toml
	@${RM} -r ${WRKSRC_crate_stencil-color}/app/tern/goldens
	@${REINPLACE_CMD} -e 's|^\[patch\.crates-io\]|[patch."crates-io"]|' ${WRKSRC}/Cargo.toml
	@${REINPLACE_CMD} -e 's|target_os = "linux"|any(target_os = "linux", target_os = "freebsd")|' \
		${WRKSRC_crate_stencil-clipboard}/lib/clipboard/Cargo.toml \
		${WRKSRC_crate_stencil-clipboard}/lib/clipboard/src/lib.rs
	@${REINPLACE_CMD} \
		-e '1s@^#!.*@#!${LOCALBASE}/bin/bun@' \
		-e 's@libc\.so\.6@libc.so.7@g' \
		-e 's@=== *"darwin" *? *104 *: *108@!=="linux"?104:108@' \
		-e 's@process\.platform *=== *"linux" *|| *process\.platform *=== *"darwin"@process.platform!=="win32"@' \
		-e 's@process\.platform *!== *"linux" *&& *process\.platform *!== *"darwin"@process.platform==="win32"@' \
		-e 's@case"linux":{let \([a-z]*\)=\["google-chrome-stable"@case"freebsd":&@' \
		-e 's@`apt-get install chromium`@`pkg install chromium`@' \
		-e 's@Bun\.file([^()]*([^()]*([^()]*([^()]*)),"manager\.json"))@Bun.file("${APPDIR}/manager.json")@' \
		${NPM_WRKSRC}/${NPM_PACKAGE}/dist/cli.js
	@for s in '#!${LOCALBASE}/bin/bun' 'libc.so.7' '!=="linux"?104:108' \
		'process.platform!=="win32";if(' \
		'if(process.platform==="win32")console.error("XDG' \
		'case"freebsd":case"linux":{let' 'pkg install chromium' \
		'Bun.file("${APPDIR}/manager.json")'; do \
		${GREP} -qF "$$s" ${NPM_WRKSRC}/${NPM_PACKAGE}/dist/cli.js || { \
			${ECHO_MSG} "===> string missing in the bundle: $$s"; \
			${FALSE}; \
		}; \
	done

post-build:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/bun \
		scripts/stamp-native-version.ts ${ADDON}

do-install:
	@${MKDIR} ${STAGEDIR}${APPDIR}
	cd ${NPM_WRKSRC:H} && \
		${COPYTREE_SHARE} node_modules ${STAGEDIR}${APPDIR}
	@${FIND} ${STAGEDIR}${APPDIR} -type d -name .bin -prune -exec ${RM} -r {} +
	${INSTALL_LIB} ${ADDON} \
		${STAGEDIR}${APPDIR}/node_modules/${NPM_PACKAGE}/node_modules/@oh-my-pi/pi-natives/native/pi_natives.freebsd-${ADDON_ARCH}.node
	@${ECHO_CMD} '{"manager": "pkg", "name": "pkg"}' > ${STAGEDIR}${APPDIR}/manager.json
	@${CHMOD} ${BINMODE} ${STAGEDIR}${APPDIR}/node_modules/${NPM_PACKAGE}/dist/cli.js
	${RLN} ${STAGEDIR}${APPDIR}/node_modules/${NPM_PACKAGE}/dist/cli.js \
		${STAGEDIR}${PREFIX}/bin/omp

post-install:
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} lib/${PORTNAME} \( -type f -o -type l \) | ${SORT} >> ${TMPPLIST}

do-test:
	${SETENV} ${TEST_ENV} ${STAGEDIR}${PREFIX}/bin/omp --smoke-test

.include <bsd.port.mk>
