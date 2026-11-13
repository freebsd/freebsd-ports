PORTNAME=	purescript
DISTVERSIONPREFIX=v
DISTVERSION=	0.15.17
CATEGORIES=	lang haskell

MAINTAINER=	haskell@FreeBSD.org
COMMENT=	Functional language that compiles to JavaScript
WWW=		https://www.purescript.org/ \
		https://hackage.haskell.org/package/purescript

LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	ghc-9.8.4:lang/ghc98

USES=		cabal

USE_GITHUB=	yes
BINARY_ALIAS=	git=true

CABAL_EXECUTABLES=	purs
CABAL_FLAGS=		release
CABAL_PROJECT=		append

.include <bsd.port.mk>
