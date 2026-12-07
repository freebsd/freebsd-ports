PORTNAME=	corfu-prescient.el
DISTVERSIONPREFIX=	v
DISTVERSION=	6.3.3
CATEGORIES=	editors elisp

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Sort and filter Corfu candidates with prescient.el
WWW=		https://github.com/radian-software/prescient.el

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

RUN_DEPENDS=	corfu>=1.1:editors/corfu \
		prescient.el>=${DISTVERSION}:editors/prescient.el

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	radian-software
GH_PROJECT=	prescient.el

NO_ARCH=	yes

PLIST_FILES=	${ELISP_FILES:S|^|${ELISPDIR}/|}

ELISPDIR=	${EMACS_SITE_LISPDIR}/${PORTNAME}
ELISP_FILES=	corfu-prescient-autoloads.el corfu-prescient.el

post-extract:
	@${FIND} ${WRKSRC} -maxdepth 1 -name '*.el' \
		! -name corfu-prescient.el -delete

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/corfu-prescient-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${ELISPDIR}
	${INSTALL_DATA} ${ELISP_FILES:S|^|${WRKSRC}/|} \
		${STAGEDIR}${PREFIX}/${ELISPDIR}

.include <bsd.port.mk>
