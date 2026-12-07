PORTNAME=	socialmediascraper-mcp
DISTVERSION=	0.1.1
CATEGORIES=	net
MASTER_SITES=	https://github.com/aistudio12/socialmediascraper-mcp-node/releases/download/v0.1.1/:client \
		https://raw.githubusercontent.com/aistudio12/socialmediascraper-mcp-node/bd8a209862a32f5e713006b0451aa5ee10a4c816/examples/homebrew/:metadata \
		https://registry.npmjs.org/@modelcontextprotocol/core/-/:npm0 \
		https://registry.npmjs.org/@modelcontextprotocol/server/-/:npm1 \
		https://registry.npmjs.org/ajv/-/:npm2 \
		https://registry.npmjs.org/fast-deep-equal/-/:npm3 \
		https://registry.npmjs.org/fast-uri/-/:npm4 \
		https://registry.npmjs.org/json-schema-traverse/-/:npm5 \
		https://registry.npmjs.org/require-from-string/-/:npm6 \
		https://registry.npmjs.org/zod/-/:npm7
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}:client \
		npm-shrinkwrap.json:metadata \
		smoke.cjs:metadata \
		core-2.4.0.tgz:npm0 \
		server-2.4.0.tgz:npm1 \
		ajv-8.20.0.tgz:npm2 \
		fast-deep-equal-3.1.3.tgz:npm3 \
		fast-uri-3.1.9.tgz:npm4 \
		json-schema-traverse-1.0.0.tgz:npm5 \
		require-from-string-2.0.2.tgz:npm6 \
		zod-4.6.7.tgz:npm7
DIST_SUBDIR=	${PORTNAME}
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	rhua4070@gmail.com
COMMENT=	Node stdio MCP client for local social-data request planning
WWW=		https://socialmediascraper.org/

LICENSE=	MIT APACHE20 BSD3CLAUSE
LICENSE_COMB=	multi
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	npm${NODEJS_SUFFIX}>=0:www/npm${NODEJS_SUFFIX}

USES=		nodejs:22,build,run tar:tgz

NO_ARCH=	yes
WRKSRC=		${WRKDIR}/package

SUB_FILES=	socialmediascraper-mcp socialmediascraper-mcp-source-test
SUB_LIST=	NODE=${LOCALBASE}/bin/node \
		APPDIR=${PREFIX}/libexec/${PORTNAME} \
		SOURCE_DIR=${WRKSRC}

# Every dependency tarball is an explicit distfile. No registry access is
# required during build; npm verifies the upstream integrity-locked shrinkwrap.
NPM_TARBALLS=	core-2.4.0.tgz \
		server-2.4.0.tgz \
		ajv-8.20.0.tgz \
		fast-deep-equal-3.1.3.tgz \
		fast-uri-3.1.9.tgz \
		json-schema-traverse-1.0.0.tgz \
		require-from-string-2.0.2.tgz \
		zod-4.6.7.tgz
NPM_ENV=	NPM_CONFIG_USERCONFIG=${WRKDIR}/npm-userconfig \
		NPM_CONFIG_GLOBALCONFIG=${WRKDIR}/npm-globalconfig \
		NPM_CONFIG_CACHE=${WRKDIR}/npm-cache \
		NODE_AUTH_TOKEN= NPM_TOKEN=

post-extract:
	${CP} ${DISTDIR}/${DIST_SUBDIR}/npm-shrinkwrap.json ${WRKSRC}/
	# npm 12 reads package-lock.json; preserve the original locked bytes as both names.
	${CP} ${WRKSRC}/npm-shrinkwrap.json ${WRKSRC}/package-lock.json

pre-build:
	${TOUCH} ${WRKDIR}/npm-userconfig ${WRKDIR}/npm-globalconfig

do-build:
.for _tarball in ${NPM_TARBALLS}
	${SETENV} ${NPM_ENV} ${LOCALBASE}/bin/npm cache add \
		${DISTDIR}/${DIST_SUBDIR}/${_tarball} --offline --ignore-scripts
.endfor
	cd ${WRKSRC} && ${SETENV} ${NPM_ENV} ${LOCALBASE}/bin/npm --prefix=${WRKSRC} ci \
		--offline --omit=dev --ignore-scripts --no-audit --no-fund

post-build:
	${LOCALBASE}/bin/node -e 'const f=require("node:fs"); \
		if(!f.readFileSync(process.argv[1]).equals( \
		f.readFileSync(process.argv[2])))process.exit(1)' \
		${WRKSRC}/npm-shrinkwrap.json ${WRKSRC}/package-lock.json

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/libexec/${PORTNAME}
	cd ${WRKSRC} && ${COPYTREE_SHARE} "src catalog node_modules" \
		${STAGEDIR}${PREFIX}/libexec/${PORTNAME}
.for _file in LICENSE README.md PRIVACY.md PUBLICATION_STATUS.md SECURITY.md PROVENANCE.json package.json npm-shrinkwrap.json package-lock.json
	${INSTALL_DATA} ${WRKSRC}/${_file} ${STAGEDIR}${PREFIX}/libexec/${PORTNAME}/
.endfor
	${INSTALL_SCRIPT} ${WRKDIR}/socialmediascraper-mcp ${STAGEDIR}${PREFIX}/bin/

# These are protocol assertions using synthetic input and default-off execution.
do-test:
	${INSTALL_SCRIPT} ${WRKDIR}/socialmediascraper-mcp-source-test \
		${WRKDIR}/mcp-source-test-executable
	${LOCALBASE}/bin/node ${DISTDIR}/${DIST_SUBDIR}/smoke.cjs \
		${WRKDIR}/mcp-source-test-executable

.include <bsd.port.mk>
