PORTNAME=	nim
DISTVERSIONPREFIX=	v
DISTVERSION=	2.4.4
CATEGORIES=	lang

MAINTAINER=	ports@nicandneal.net
COMMENT=	Nim programming language
WWW=		https://nim-lang.org/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/copying.txt

LIB_DEPENDS=	libpcre.so:devel/pcre
TEST_DEPENDS=	node>=0:www/node

USES=		compiler:c11 cpe tar:xz gmake
CPE_VENDOR=	nim-lang

USE_GITHUB=	yes

GH_TUPLE=	nim-lang:Nim:${DISTVERSIONPREFIX}${DISTVERSION} \
		nim-lang:csources_v4:a7a446aa4e2d73cf120c6735b7c1a903cfddb56a:csources/csources_v4 \
		nim-lang:checksums:5c132cd332cce5d64a0da9ac3e4c9664313dccb4:dist_checksums/dist/checksums \
		nim-lang:nimony:95afaa04c950bca65dd34054e39aba68956b14ff:nimony/dist/nimony

SUB_FILES=	pkg-message

OPTIONS_DEFINE=		DOCS TOOLS
OPTIONS_DEFAULT=	TOOLS
OPTIONS_SUB=		yes

DOCS_GH_TUPLE=	nitely:nim-regex:v0.27.0:regex/build/deps/nim-regex \
		nitely:nim-unicodedb:v0.14.1:unicodedb/build/deps/nim-unicodedb

TOOLS_DESC=	Build and install nim tools, not including nimble nor nimfind

TEST_BINARY_ALIAS=	node=nodejs

.include <bsd.port.pre.mk>

CLIST=	nim.cfg nimdoc.cfg nimdoc.tex.cfg
DLIST=	dochack.nim dochack.js fuzzysearch.nim
TLIST=	nimgrep nimpretty nimsuggest testament

NIMDIR=	${STAGEDIR}${PREFIX}/nim

do-build:
	cd ${WRKSRC} && ${SETENV} CC="${CC}" LINKER="${CC}" \
		COMP_FLAGS="${CPPFLAGS} ${CFLAGS}" LINK_FLAGS="${LDFLAGS}" \
		${SH} build_all.sh
	cd ${WRKSRC} && bin/nim c --parallelBuild=${MAKE_JOBS_NUMBER} \
		--nimcache=${WRKDIR}/nimcache --noNimblePath --skipUserCfg \
		--skipParentCfg --hints:off -d:release koch
	cd ${WRKSRC} && ./koch boot --parallelBuild=${MAKE_JOBS_NUMBER} \
		-d:release --nimcache=${WRKDIR}/nimcache --skipUserCfg \
		--skipParentCfg --hints:off
	cd ${WRKSRC} && bin/nim c --parallelBuild=${MAKE_JOBS_NUMBER} \
		-d:release --nimcache=${WRKDIR}/nimcache --app:lib \
		-d:createNimRtl lib/nimrtl.nim

do-build-DOCS-on:
	cd ${WRKSRC} && ./koch --localdocs docs \
		-d:release --nimcache=${WRKDIR}/nimcache --docCmd=skip \
		--skipUserCfg --skipParentCfg --hints:off

do-build-TOOLS-on:
	cd ${WRKSRC} && ./koch tools --parallelBuild=${MAKE_JOBS_NUMBER} \
		--skipUserCfg --skipParentCfg --hints:off \
		-d:release --nimcache=${WRKSRC}/nimcache

do-install:
	${MKDIR} ${NIMDIR}/bin \
		 ${NIMDIR}/lib/compiler \
		 ${NIMDIR}/config
	# Install nim compiler
	${INSTALL_PROGRAM} ${WRKSRC}/bin/nim ${NIMDIR}/bin
	${STRIP_CMD} ${NIMDIR}/bin/nim
	# Install lib nim rtl
	${INSTALL_LIB} ${WRKSRC}/lib/libnimrtl.so ${NIMDIR}/lib
	# Install nim lib files
	(cd ${WRKSRC}/lib && ${COPYTREE_SHARE} . ${NIMDIR}/lib "! -name libnimrtl.so")
	(cd ${WRKSRC}/compiler && ${COPYTREE_SHARE} . ${NIMDIR}/lib/compiler "! -name nim ! -name nim1")
	(cd ${WRKSRC}/dist/checksums && ${COPYTREE_SHARE} . ${NIMDIR}/lib/dist/checksums)
	# Configuration files
	${INSTALL_DATA} ${CLIST:S|^|${WRKSRC}/config/|} ${NIMDIR}/config

do-install-DOCS-on:
	${FIND} ${WRKSRC}/doc -name "*.idx" -delete
	${MKDIR} ${NIMDIR}/doc \
		 ${NIMDIR}/tools/dochack
	(cd ${WRKSRC}/doc && ${COPYTREE_SHARE} . ${NIMDIR}/doc)
	${INSTALL_SCRIPT} ${DLIST:S|^|${WRKSRC}/tools/dochack/|} ${NIMDIR}/tools/dochack

do-install-TOOLS-on:
	${INSTALL_PROGRAM} ${TLIST:S|^|${WRKSRC}/bin/|} ${NIMDIR}/bin

do-test:
	cd ${WRKSRC} && ${SETENV} ./koch test all -d:release \
	--nimcache=${WRKDIR}/nimcache --putenv:"PATH=${PATH}"

.include <bsd.port.post.mk>
