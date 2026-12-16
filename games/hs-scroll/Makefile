PORTNAME=	scroll
DISTVERSION=	1.20250228.2
PORTREVISION=	1
CATEGORIES=	games haskell

MAINTAINER=	haskell@FreeBSD.org
COMMENT=	Roguelike game
WWW=		https://joeyh.name/code/scroll/

LICENSE=	GPLv2

BROKEN_FreeBSD_15=	c2hs chokes on /usr/include/ncurses.h:523: The symbol 'bool' does not fit here.
BROKEN_FreeBSD_16=	c2hs chokes on /usr/include/ncurses.h:523: The symbol 'bool' does not fit here.
DEPRECATED=		Does not build for FreeBSD 15+
EXPIRATION_DATE=	2027-01-30

USES=		cabal

.include <bsd.port.mk>
