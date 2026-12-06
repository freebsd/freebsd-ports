PORTNAME=	prescient.el
DISTVERSIONPREFIX=	v
DISTVERSION=	6.3.3
CATEGORIES=	editors elisp

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Simple but effective sorting and filtering for Emacs
WWW=		https://github.com/radian-software/prescient.el

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	radian-software

NO_ARCH=	yes

PLIST_FILES=	${ELISP_FILES:S|^|${ELISPDIR}/|}
PORTDOCS=	README.md

OPTIONS_DEFINE=	DOCS

ELISPDIR=	${EMACS_SITE_LISPDIR}/${PORTNAME}
ELISP_FILES=	prescient-autoloads.el prescient.el

post-extract:
	@${RM} ${WRKSRC}/*-prescient.el

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/prescient-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${ELISPDIR}
	${INSTALL_DATA} ${ELISP_FILES:S|^|${WRKSRC}/|} \
		${STAGEDIR}${PREFIX}/${ELISPDIR}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.md ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
