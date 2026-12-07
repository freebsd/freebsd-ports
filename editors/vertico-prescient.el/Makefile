PORTNAME=	vertico-prescient.el
DISTVERSIONPREFIX=	v
DISTVERSION=	6.3.3
CATEGORIES=	editors elisp

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Sort and filter Vertico candidates with prescient.el
WWW=		https://github.com/radian-software/prescient.el

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

RUN_DEPENDS=	compat.el>=29.1:misc/compat.el \
		prescient.el>=${DISTVERSION}:editors/prescient.el \
		vertico.el>=0.28:editors/vertico.el

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	radian-software
GH_PROJECT=	prescient.el

NO_ARCH=	yes

PLIST_FILES=	${ELISP_FILES:S|^|${ELISPDIR}/|}

ELISPDIR=	${EMACS_SITE_LISPDIR}/${PORTNAME}
ELISP_FILES=	vertico-prescient-autoloads.el vertico-prescient.el

post-extract:
	@${FIND} ${WRKSRC} -maxdepth 1 -name '*.el' \
		! -name vertico-prescient.el -delete

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/vertico-prescient-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${ELISPDIR}
	${INSTALL_DATA} ${ELISP_FILES:S|^|${WRKSRC}/|} \
		${STAGEDIR}${PREFIX}/${ELISPDIR}

.include <bsd.port.mk>
