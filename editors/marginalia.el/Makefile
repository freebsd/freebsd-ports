PORTNAME=	marginalia.el
DISTVERSION=	2.11
PORTREVISION=	1
CATEGORIES=	editors elisp

MAINTAINER=	patmaddox@FreeBSD.org
COMMENT=	Marginalia in the Emacs minibuffer
WWW=		https://github.com/minad/marginalia

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	compat.el>=31.0.0.0:misc/compat.el

USES=		emacs:build
USE_GITHUB=	yes
GH_ACCOUNT=	minad
GH_PROJECT=	marginalia

CONFLICTS_INSTALL=	marginalia.el-emacs_*

NO_ARCH=	yes

OPTIONS_DEFINE=	DOCS

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/marginalia-autoloads.el ${WRKSRC}

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}
	${INSTALL_DATA} ${WRKSRC}/*.el \
		${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.org ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
