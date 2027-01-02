PORTNAME=	deepseek-harness
DISTVERSION=	0.4.0-rc.2
CATEGORIES=	misc

MAINTAINER=	4nnalesa@gmail.com
COMMENT=	Open-source agent harness built on Cordis plugin architecture
WWW=		https://github.com/deepseek-ai/deepseek-harness

LICENSE=	MIT APACHE20 BSD2CLAUSE BSD3CLAUSE BlueOak100 ISCL MPL20 OFL11 \
		PSFL 0BSD
LICENSE_COMB=	multi
LICENSE_NAME_BlueOak100=	Blue Oak Model License 1.0.0
LICENSE_FILE_BlueOak100=	${WRKSRC}/dsh/node_modules/tar/LICENSE.md
LICENSE_FILE_MIT=	${WRKSRC}/dsh/LICENSE
LICENSE_PERMS_BlueOak100=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	require-builtin needs an architecture-specific V8 backend

BUILD_DEPENDS=	esbuild:devel/esbuild \
		vips>=8.18.7:graphics/vips
LIB_DEPENDS=	libvips-cpp.so:graphics/vips
RUN_DEPENDS=	bash:shells/bash \
		rg:textproc/ripgrep

USES=		gmake gnome nodejs npm:npm,build pkgconfig python:build \
		shebangfix
USE_GITHUB=	nodefault
GH_TUPLE=	deepseek-ai:dsh-node-addon-require-builtin:a58d3599a2e551d7d706d1ff796c9fd4bbaff63c:narb/native/require-builtin \
		nodejs:node-addon-api:v8.9.0:napi/native/require-builtin/node_modules/node-addon-api
USE_GNOME=	glib20
USE_RC_SUBR=	dsh_web
USERS=		dsh
GROUPS=		dsh

SHEBANG_LANG=	node
SHEBANG_FILES=	dsh/lib/bin.js

EXTRACT_AFTER_ARGS=	--no-same-owner --no-same-permissions \
			--exclude '*.map' --exclude '*.tsbuildinfo' \
			--exclude prebuilds \
			--exclude node_modules/.package-lock.json \
			--exclude node_modules/@openai/codex \
			--exclude node_modules/koffi \
			--exclude node_modules/node-pty/third_party

NPM_FETCH_FLAGS=	--omit=dev --omit=optional --no-bin-links

SUB_FILES=	pkg-message
SUB_LIST=	PNPM_VERSION=11.28.5

PLIST_FILES=	bin/dsh

_APP=		${PREFIX}/lib/node_modules/@deepseek-ai/dsh
_SCOPE=		${WRKSRC}/dsh/node_modules/@deepseek-ai
_NARB=		${WRKSRC}/dsh/node_modules/node-addon-require-builtin/build/napi/napi-v9-freebsd-${NPM_NODEJS_ARCH}
_GYP=		${SETENV} -u MAKEFLAGS ${MAKE_ENV} MAKE=${GMAKE} PYTHON=${PYTHON_CMD} \
		npm_config_offline=true node-gyp rebuild \
		--nodedir=${LOCALBASE} --jobs=${MAKE_JOBS_NUMBER}
_ESBUILD=	esbuild --bundle --platform=node --format=esm \
		--target=node${NODEJS_VERSION} --packages=external --outdir=lib

.include <bsd.port.options.mk>

.if ${NODEJS_DEFAULT} == 22
IGNORE=		requires Node.js 24 or newer
.endif

post-extract:
	@${MV} ${WRKSRC}/node_modules/@deepseek-ai/dsh ${WRKSRC}/dsh
	@${MV} ${WRKSRC}/node_modules ${WRKSRC}/dsh/

post-patch:
	@${REINPLACE_CMD} -e 's|/bin/bash|${LOCALBASE}/bin/bash|g' \
		${_SCOPE}/dsh-terminal-bash/src/config.ts
	@${REINPLACE_CMD} -e 's|%%LOCALBASE%%|${LOCALBASE}|g' \
		${_SCOPE}/dsh-util-ripgrep/src/index.ts \
		${_SCOPE}/dsh-subagent-codex/src/run.ts
	@cd ${WRKSRC}/dsh && ${SETENV} ${MAKE_ENV} npm pkg set --offline \
		dependencies.@deepseek-ai/dsh-subagent-codex=${DISTVERSION}
	@cd ${_SCOPE}/dsh-subagent-codex && ${SETENV} ${MAKE_ENV} npm pkg delete \
		--offline dependencies.@openai/codex

do-build:
.for module in subagent-codex terminal-bash util-ripgrep
	cd ${_SCOPE}/dsh-${module} && ${_ESBUILD} src/index.ts
.endfor
	@${RM} ${_SCOPE}/dsh-subprocess-local/lib/*.js
	cd ${_SCOPE}/dsh-subprocess-local && ${_ESBUILD} --splitting \
		src/index.ts src/output.ts runner=src/bin.ts
	@${MKDIR} ${_SCOPE}/node-addon-system/bin
	${CC} ${CFLAGS} -std=c11 -fPIC -fvisibility=hidden -DNAPI_VERSION=8 \
		-I${LOCALBASE}/include/node -shared ${LDFLAGS} \
		-o ${_SCOPE}/node-addon-system/bin/system.node \
		${_SCOPE}/node-addon-system/src/flock.c
	cd ${WRKSRC}/native/require-builtin/packages/native && \
		${_GYP} --narb_product=require-builtin --narb_backend=napi && \
		${MKDIR} ${_NARB} && ${CP} build/Release/require_builtin.node ${_NARB}
.for dir in node-pty sharp/src
	cd ${WRKSRC}/dsh/node_modules/${dir} && ${_GYP} && \
		${MV} build build-tmp && ${MKDIR} build/Release && \
		${MV} build-tmp/Release/*.node build/Release && ${RM} -r build-tmp
.endfor

post-build:
	@cd ${WRKSRC}/dsh/node_modules && ${RM} -r node-addon-api \
		node-pty/binding.gyp node-pty/src \
		sharp/src/binding.gyp sharp/src/*.cc sharp/src/*.h
	@${FIND} ${WRKSRC}/dsh -type f \( -name '*.orig' -o -name '*.bak' \) -delete

do-install:
	@${MKDIR} ${STAGEDIR}${_APP}
	@cd ${WRKSRC}/dsh && ${COPYTREE_SHARE} . ${STAGEDIR}${_APP} \
		"! -type d ! -path ./lib/bin.js"
	${INSTALL_SCRIPT} ${WRKSRC}/dsh/lib/bin.js ${STAGEDIR}${_APP}/lib
	${RLN} ${STAGEDIR}${_APP}/lib/bin.js ${STAGEDIR}${PREFIX}/bin/dsh
	@${FIND} ${STAGEDIR}${_APP} -type f -name '*.node' \
		-exec ${STRIP_CMD} {} + -exec ${CHMOD} ${BINMODE} {} +
	@cd ${STAGEDIR}${PREFIX} && ${FIND} -s lib/node_modules ! -type d >> ${TMPPLIST}

do-test:
	cd ${STAGEDIR}${_APP} && ${SETENV} ${TEST_ENV} ${LOCALBASE}/bin/node \
		${FILESDIR}/smoke.cjs ${LOCALBASE}/bin/bash ${STAGEDIR}${PREFIX}/bin/dsh

.include <bsd.port.mk>
