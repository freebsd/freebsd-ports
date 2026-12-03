PORTNAME=	orderless.el
DISTVERSION=	1.7
PORTREVISION=	1
CATEGORIES=	editors elisp

MAINTAINER=	patmaddox@FreeBSD.org
COMMENT=	Emacs completion style that matches multiple regexps in any order
WWW=		https://github.com/oantolin/orderless

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	compat.el>=31.0.0.0:misc/compat.el

USES=		emacs:build makeinfo
USE_GITHUB=	yes
GH_ACCOUNT=	oantolin
GH_PROJECT=	orderless

CONFLICTS_INSTALL=	orderless.el-emacs_*

NO_ARCH=	yes

INFO=		orderless

OPTIONS_DEFINE=	DOCS

do-build:
	${EMACS_CMD} -q --batch -f loaddefs-generate-batch \
		${WRKSRC}/orderless-autoloads.el ${WRKSRC}
	cd ${WRKSRC} && ${MAKEINFO} --no-split orderless.texi

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}
	${INSTALL_DATA} ${WRKSRC}/*.el ${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}
	${INSTALL_DATA} ${WRKSRC}/orderless.info ${STAGEDIR}${PREFIX}/${INFO_PATH}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.org ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
