PORTNAME=	embark
DISTVERSION=	1.2
CATEGORIES=	editors elisp

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Emacs Mini-Buffer Actions Rooted in Keymaps
WWW=		https://github.com/oantolin/embark

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	compat.el>=30.0.0.0:misc/compat.el

USES=		emacs:build makeinfo
USE_GITHUB=	yes
GH_ACCOUNT=	oantolin

NO_ARCH=	yes

INFO=		embark
PLIST_FILES=	${ELISP_FILES:S|^|${ELISPDIR}/|}
PORTDOCS=	README.org

OPTIONS_DEFINE=	DOCS

ELISPDIR=	${EMACS_SITE_LISPDIR}/${PORTNAME}
ELISP_FILES=	embark-autoloads.el embark-consult.el embark-org.el embark.el

post-extract:
	@${RM} ${WRKSRC}/avy-embark-collect.el

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/embark-autoloads.el ${WRKSRC}
	cd ${WRKSRC} && ${MAKEINFO} --no-split embark.texi

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${ELISPDIR}
	${INSTALL_DATA} ${ELISP_FILES:S|^|${WRKSRC}/|} \
		${STAGEDIR}${PREFIX}/${ELISPDIR}
	${INSTALL_DATA} ${WRKSRC}/embark.info ${STAGEDIR}${PREFIX}/${INFO_PATH}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.org ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
