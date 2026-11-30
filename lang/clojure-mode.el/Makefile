PORTNAME=	clojure-mode.el
PORTVERSION=	5.24.0
DISTVERSIONPREFIX=	v
PORTEPOCH=	1
CATEGORIES=	lang elisp

MAINTAINER=	yudikur245@gmail.com
COMMENT=	Emacs lisp module for the Clojure language
WWW=		https://github.com/clojure-emacs/clojure-mode

LICENSE=	GPLv3+

USES=		emacs
USE_GITHUB=	yes
GH_ACCOUNT=	clojure-emacs
GH_PROJECT=	clojure-mode

CONFLICTS_INSTALL=	clojure-mode.el-emacs_*

NO_ARCH=	yes
NO_BUILD=	yes

do-install:
	${INSTALL_DATA} ${WRKSRC}/clojure-mode.el \
		${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}
	${INSTALL_DATA} ${WRKSRC}/clojure-mode-extra-font-locking.el \
		${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}
	${INSTALL_DATA} ${WRKSRC}/test.clj \
		${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}

.include <bsd.port.mk>
