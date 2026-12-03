PORTNAME=	consult.el
DISTVERSION=	3.6
PORTREVISION=	1
CATEGORIES=	editors elisp

MAINTAINER=	patmaddox@FreeBSD.org
COMMENT=	Consulting completing-read
WWW=		https://github.com/minad/consult

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	compat.el>=31.0.0.0:misc/compat.el

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	minad
GH_PROJECT=	consult

CONFLICTS_INSTALL=	consult.el-emacs_*

NO_ARCH=	yes

ELISP_FILES=	${WRKSRC}/*.el

OPTIONS_DEFINE=	DOCS

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/consult-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}/consult
	${INSTALL_DATA} ${ELISP_FILES} \
		${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}/consult

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.org ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
