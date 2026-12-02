PORTNAME=	lsyncd
DISTVERSIONPREFIX=	v
DISTVERSION=	2.3.1
CATEGORIES=	sysutils

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Live Syncing (Mirror) Daemon
WWW=		https://lsyncd.github.io/lsyncd/

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libinotify.so:devel/libinotify
RUN_DEPENDS=	rsync:net/rsync

USES=		cmake localbase:ldflags lua
USE_GITHUB=	yes
USE_RC_SUBR=	lsyncd

# FindLua.cmake picks the newest Lua it finds; use the one from USES=lua.
CMAKE_ARGS=	-DLUA_COMPILER=${LOCALBASE}/bin/${LUAC_CMD} \
		-DLUA_EXECUTABLE=${LOCALBASE}/bin/${LUA_CMD} \
		-DLUA_INCLUDE_DIR=${LUA_INCDIR} \
		-DLUA_LIBRARY=${LUA_LIBDIR}/liblua-${LUA_VER}.so

CFLAGS+=	-D__BSD_VISIBLE # for DT_{UNKNOWN,DIR}

PLIST_FILES=	sbin/lsyncd \
		share/man/man1/lsyncd.1.gz \
		"@sample etc/lsyncd.conf.sample"
PORTEXAMPLES=	*

OPTIONS_DEFINE=	EXAMPLES

post-patch:
	@${REINPLACE_CMD} 's,%%LOCALBASE%%,${LOCALBASE},' \
		${WRKSRC}/default-rsync.lua

post-install:
	${INSTALL_DATA} ${FILESDIR}/lsyncd.conf.sample ${STAGEDIR}${PREFIX}/etc

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/examples/*.lua ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
