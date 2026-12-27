PORTNAME=	libsignal
DISTVERSIONPREFIX=	v
DISTVERSION=	0.108.8
CATEGORIES=	net-im
MASTER_SITES=	LOCAL/mikael/signal-desktop/:npm
PKGNAMESUFFIX=	-node
DISTFILES=	libsignal-node-${DISTVERSION}-npm-cache.tar.gz:npm

MAINTAINER=	mikael@FreeBSD.org
COMMENT=	Platform-agnostic APIs used by the official Signal clients and servers
WWW=		https://github.com/signalapp/libsignal

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64

EXTRACT_DEPENDS=npm:www/npm${NODEJS_SUFFIX}
BUILD_DEPENDS=	llvm-config${LLVM_DEFAULT}:devel/llvm${LLVM_DEFAULT} \
		npm:www/npm${NODEJS_SUFFIX} \
		protoc:devel/protobuf

USES=		cargo gmake nodejs:24,build python:build
USE_GITHUB=	yes
GH_ACCOUNT=	signalapp
# to get the GH_TUPLE
# git clone git@github.com:signalapp/boring.git
# cd boring
# git checkout correct_tag (grep boring Makefile.crates)
# git submodule update --init --recursive
# the hash for boringssl and fips should be printed on screen
# or browse https://github.com/signalapp/boring/tree/signal-v5.4.0/boring-sys/deps (with the correct tag: grep boring Makefile.crates)
GH_TUPLE=	google:boringssl:${BORING_REV}:boringssl

BORING_REV=	d3bf4795ad5b79d646cddf2fec687da5b9b502db
BORING_VER=	v5.4.0

# RUSTFLAGS=-Clink-dead-code is required to have a functional libsignal-node binary:
# linkme is broken with https://github.com/dtolnay/linkme/commit/64e7c63c106848481bea8f66c4885b52c26ca9ec
# It's probably related to https://github.com/dtolnay/linkme/issues/49
MAKE_ENV=	HOME=${WRKDIR} \
		PYTHON=${PYTHON_CMD} \
		RUSTFLAGS=-Clink-dead-code \
		XDG_CACHE_HOME=${WRKDIR}/.cache \
		PATH=${WRKSRC}/node_modules/.bin:${WRKSRC}/pnpmbin/node_modules/.bin:${LOCALBASE}/bin:${PATH} \

MAKE_ENV+=	RUSTC_BOOTSTRAP=aes,polyval

BINARY_ALIAS=	python3=${PYTHON_CMD}

USE_LDCONFIG=	yes

PLIST_FILES=	lib/libsignal_node.so

PNPM_VERS=	12.16.1

.include <bsd.port.options.mk>

post-extract:
	${MV} ${WRKDIR}/boringssl-${BORING_REV}/* ${WRKDIR}/boring-signal-${BORING_VER}/boring-sys/deps/boringssl

do-build:
	${ECHO_CMD} offline=true >> ${WRKSRC}/.npmrc
	${ECHO_CMD} store-dir=true >> ${WRKSRC}/.pnpm-store

	# Install pnpm in its own dir otherwise all hell breaks loose
	${MKDIR} ${WRKSRC}/pnpmbin
	${CP} ${FILESDIR}/pnpm/package* ${WRKSRC}/pnpmbin
	cd ${WRKSRC}/pnpmbin && \
		${SETENV} ${MAKE_ENV} npm install --ignore-scripts pnpm@${PNPM_VERS}

	cd ${WRKSRC}/node && \
		${SETENV} ${MAKE_ENV} npm_config_nodedir=${LOCALBASE} pnpm install
	cd ${WRKSRC}/node && \
		${SETENV} ${MAKE_ENV} npm_config_nodedir=${LOCALBASE} pnpm run build
	cd ${WRKSRC}/node && \
		${SETENV} ${MAKE_ENV} pnpm run tsc

do-install:
	${INSTALL_LIB} ${WRKSRC}/target/x86_64-unknown-freebsd/release/libsignal_node.so \
		${STAGEDIR}${PREFIX}/lib/

create-caches-tarball:
	# do some cleanup first
	${RM} -r ${WRKDIR}/.npm/_logs ${WRKDIR}/.npm/_update-notifier-last-checked

	cd ${WRKDIR} && \
		${TAR} czf libsignal-node-${DISTVERSION}-npm-cache.tar.gz .npm pnpm .cache

.include <bsd.port.mk>
