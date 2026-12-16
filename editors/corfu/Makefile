PORTNAME=	corfu
DISTVERSION=	2.16
CATEGORIES=	editors elisp

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Emacs minimalistic in-buffer completion
WWW=		https://github.com/minad/corfu

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	compat.el>=31.0.0.0:misc/compat.el

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	minad

NO_ARCH=	yes

PLIST_FILES=	${ELISP_FILES:S|^|${ELISPDIR}/|}
PORTDOCS=	README.org

OPTIONS_DEFINE=	DOCS

ELISPDIR=	${EMACS_SITE_LISPDIR}/${PORTNAME}
ELISP_FILES=	corfu-auto.el corfu-autoloads.el corfu-echo.el corfu-history.el \
		corfu-indexed.el corfu-info.el corfu-mouse.el \
		corfu-popupinfo.el corfu-quick.el corfu.el

post-extract:
	${MV} ${WRKSRC}/extensions/*.el ${WRKSRC}

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/corfu-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${ELISPDIR}
	${INSTALL_DATA} ${ELISP_FILES:S|^|${WRKSRC}/|} \
		${STAGEDIR}${PREFIX}/${ELISPDIR}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.org ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
