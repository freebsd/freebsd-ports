PORTNAME=	libgme
DISTVERSION=	0.6.6
CATEGORIES=	audio

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Collection of video game music emulators
WWW=		https://github.com/libgme/game-music-emu

LICENSE=	LGPL-2.1-or-later
LICENSE_FILE=	${WRKSRC}/license.txt

USES=		cmake compiler:c++17-lang cpe dos2unix pathfix
CPE_VENDOR=	${PORTNAME:tl}
CPE_PRODUCT=	game_music_emu
DOS2UNIX_FILES=	${PORTDOCS}
USE_GITHUB=	yes
GH_PROJECT=	game-music-emu

CMAKE_ON=	CMAKE_DISABLE_FIND_PACKAGE_SDL2
CMAKE_OFF=	ENABLE_UBSAN GME_BUILD_STATIC

PORTDOCS=	changes.txt design.txt gme.txt readme.txt

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S,^,${WRKSRC}/,} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
