PORTNAME=	neovim
DISTVERSIONPREFIX=	v
DISTVERSION=	0.13.0
CATEGORIES=	editors

MAINTAINER=	adamw@FreeBSD.org
COMMENT=	Next-generation Vim
WWW=		https://neovim.io/

LICENSE=	APACHE20

BUILD_DEPENDS=	${LUA_REFMODLIBDIR}/bit.so:devel/lua-bitop@${LUA_FLAVOR} \
		${LUA_REFMODLIBDIR}/lpeg.so:devel/lua-lpeg@${LUA_FLAVOR}
LIB_DEPENDS=	libluv.so:devel/luv \
		libmsgpack-c.so:devel/msgpack-c \
		libtree-sitter.so:devel/tree-sitter \
		libunibilium.so:devel/unibilium \
		libutf8proc.so:textproc/utf8proc \
		libuv.so:devel/libuv \
		libvterm.so:devel/libvterm
RUN_DEPENDS=	${LUA_REFMODLIBDIR}/bit.so:devel/lua-bitop@${LUA_FLAVOR} \
		${LUA_REFMODLIBDIR}/lpeg.so:devel/lua-lpeg@${LUA_FLAVOR}
TEST_DEPENDS=	gmake:devel/gmake \
		git:devel/git@tiny

USES=		cmake cpe iconv lua:51,build luajit pathfix pkgconfig

USE_GITHUB=	yes
GH_TUPLE=	tree-sitter:tree-sitter-c:v0.24.2:treesitter_c \
		tree-sitter-grammars:tree-sitter-diff:v0.2.0:treesitter_diff \
		tree-sitter-grammars:tree-sitter-lua:v0.5.0:treesitter_lua \
		tree-sitter-grammars:tree-sitter-markdown:v0.5.4:treesitter_markdown \
		tree-sitter-grammars:tree-sitter-query:v0.8.0:treesitter_query \
		tree-sitter-grammars:tree-sitter-vim:v0.8.1:treesitter_vim \
		neovim:tree-sitter-vimdoc:v4.3.0:treesitter_vimdoc

CMAKE_ARGS=	-DCMAKE_INSTALL_MANDIR:PATH="${PREFIX}/share/man" \
		-DCMAKE_LIBRARY_PATH:PATH="${LOCALBASE}/lib/lua/${LUA_VER}" \
		-DDEPS_PREFIX:PATH="${LOCALBASE}" \
		-DLUA_GEN_PRG:FILEPATH="luajit" \
		-DLUA_PRG:FILEPATH="${LUA_CMD}"

DATADIR=	${PREFIX}/share/nvim
PORTSCOUT=	limit:^[0-9\.v]+$$
PORTDATA=	runtime

OPTIONS_DEFINE=	NLS PYNVIM
OPTIONS_SUB=	yes

PYNVIM_DESC=	Enable support for plugins written in python

NLS_USES=	gettext
NLS_CMAKE_BOOL=	ENABLE_LIBINTL ENABLE_TRANSLATIONS

PYNVIM_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pynvim>=0.3.0:editors/py-pynvim@${PY_FLAVOR}
PYNVIM_USES=		python:run

post-configure:
	${MKDIR} ${BUILD_WRKSRC}/.deps/build/src
	${MV} ${WRKSRC_treesitter_c} ${BUILD_WRKSRC}/.deps/build/src/treesitter_c
	${MV} ${WRKSRC_treesitter_diff} ${BUILD_WRKSRC}/.deps/build/src/treesitter_diff
	${MV} ${WRKSRC_treesitter_lua} ${BUILD_WRKSRC}/.deps/build/src/treesitter_lua
	${MV} ${WRKSRC_treesitter_markdown} ${BUILD_WRKSRC}/.deps/build/src/treesitter_markdown
	${MV} ${WRKSRC_treesitter_query} ${BUILD_WRKSRC}/.deps/build/src/treesitter_query
	${MV} ${WRKSRC_treesitter_vim} ${BUILD_WRKSRC}/.deps/build/src/treesitter_vim
	${MV} ${WRKSRC_treesitter_vimdoc} ${BUILD_WRKSRC}/.deps/build/src/treesitter_vimdoc
	${MAKE_ENV} ${CMAKE_BIN} -S ${WRKSRC}/cmake.deps -B ${BUILD_WRKSRC}/.deps ${CMAKE_ARGS} \
		-DUSE_BUNDLED:BOOL=OFF -DUSE_BUNDLED_TS_PARSERS:BOOL=ON \
		-DUSE_EXISTING_SRC_DIR:BOOL=ON

post-build:
	${CMAKE_BIN} --build ${BUILD_WRKSRC}/.deps

post-stage:
	cd ${BUILD_WRKSRC}/.deps/usr/lib/nvim && ${COPYTREE_SHARE} parser ${STAGEDIR}${PREFIX}/lib/nvim
	${FIND} ${STAGEDIR}${PREFIX}/lib/nvim -name "*.so" -exec ${STRIP_CMD} {} +

do-test:
	# Restrict tests to unittest target while functionaltest target fails
	${GMAKE} -C ${WRKSRC} unittest

versions:
	for r in \
		tree-sitter/tree-sitter-c \
		tree-sitter-grammars/tree-sitter-diff \
		tree-sitter-grammars/tree-sitter-lua \
		tree-sitter-grammars/tree-sitter-markdown \
		tree-sitter-grammars/tree-sitter-query \
		tree-sitter-grammars/tree-sitter-vim \
		neovim/tree-sitter-vimdoc; \
	do \
		${PRINTF} '%-20s %s\n' "$${r##*/}" \
		"$$(curl -fsSL https://api.github.com/repos/$$r/releases/latest \
		| perl -MJSON::PP -e 'use v5.38; say decode_json(do {local $$/; <>})->{tag_name}')"; \
	done
.include <bsd.port.mk>
