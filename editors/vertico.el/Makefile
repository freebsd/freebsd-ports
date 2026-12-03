PORTNAME=	vertico.el
DISTVERSION=	2.10
PORTREVISION=	1
CATEGORIES=	editors elisp

MAINTAINER=	patmaddox@FreeBSD.org
COMMENT=	VERTical Interactive COmpletion for Emacs
WWW=		https://github.com/minad/vertico

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	compat.el>=31.0.0.0:misc/compat.el

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	minad
GH_PROJECT=	vertico

CONFLICTS_INSTALL=	vertico.el-emacs_*

NO_ARCH=	yes

ELISP_FILES=	${WRKSRC}/*.el

OPTIONS_DEFINE=	DOCS

post-extract:
	${MV} ${WRKSRC}/extensions/*.el ${WRKSRC}

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/vertico-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}/vertico
	${INSTALL_DATA} ${ELISP_FILES} \
		${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}/vertico

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.org ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
