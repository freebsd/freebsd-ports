PORTNAME=	happy
DISTVERSION=	2.2.1
CATEGORIES=	devel haskell

MAINTAINER=	haskell@FreeBSD.org
COMMENT=	Parser generator for Haskell
WWW=		https://www.haskell.org/happy/ \
		https://hackage.haskell.org/package/happy

LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cabal

CABAL_WRAPPER_SCRIPTS=	${CABAL_EXECUTABLES}

PORTDATA=	HappyTemplate*
PORTEXAMPLES=	*

OPTIONS_DEFINE=	EXAMPLES

post-install:
	${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} $$(${FIND} ${WRKSRC} -name 'HappyTemplate*') ${STAGEDIR}${DATADIR}

post-install-EXAMPLES-on:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	cd ${WRKSRC}/examples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
