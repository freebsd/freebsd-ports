PORTNAME=	gitit
DISTVERSION=	0.16.1
CATEGORIES=	www haskell

MAINTAINER=	haskell@FreeBSD.org
COMMENT=	Wiki using Happstack and Pandoc, and Darcs or Git or Mercurial
WWW=		https://hackage.haskell.org/package/gitit \
		https://github.com/jgm/gitit/

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cabal cpe
CPE_VENDOR=	gitit_project
USE_RC_SUBR=	gitit

CABAL_EXECUTABLES=	gitit expireGititCache
CABAL_REVISION=		1
CABAL_WRAPPER_SCRIPTS=	gitit

OPTIONS_DEFAULT=	GIT
OPTIONS_MULTI=		BACKEND
OPTIONS_MULTI_BACKEND=	DARCS GIT MERCURIAL

BACKEND_DESC=		Storage backend
DARCS_DESC=		Darcs backend support
GIT_DESC=		Git backend support
MERCURIAL_DESC=		Mercurial backend support

DARCS_RUN_DEPENDS=	darcs:devel/hs-darcs
GIT_RUN_DEPENDS=	git:devel/git
MERCURIAL_RUN_DEPENDS=	hg:devel/mercurial

post-install:
	cd ${WRKSRC} && \
		${FIND} data -name '*.orig' -delete && \
		${COPYTREE_SHARE} "data README.markdown" ${STAGEDIR}${DATADIR}

.include <bsd.port.mk>
