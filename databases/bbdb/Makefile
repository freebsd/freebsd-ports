PORTNAME=	bbdb
DISTVERSION=	3.3.0
CATEGORIES=	databases elisp
# Savannah has been unreliable and github.com/emacsmirror/bbdb no longer mirrors
# tags, so host the cgit snapshot of the v3.3.0 tag.
MASTER_SITES=	LOCAL/jrm

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Big Brother Database
WWW=		https://savannah.nongnu.org/projects/bbdb/

LICENSE=	GPLv3+

USES=		autoreconf emacs:build gmake makeinfo

BBDB_LISPDIR=	${EMACS_SITE_LISPDIR}/${PORTNAME}
GNU_CONFIGURE=	yes

CONFLICTS_INSTALL=	bbdb-emacs_*

NO_ARCH=	yes

INFO=		bbdb
PLIST_SUB+=	BBDB_LISPDIR=${BBDB_LISPDIR}
PORTDOCS=	bbdb.pdf

OPTIONS_DEFINE=		DOCS
DOCS_USES=		tex
DOCS_USE=		TEX=latex:build
DOCS_CONFIGURE_ENABLE=	pdf

# Upstream's bbdb-loaddefs.el is not picked up by the FreeBSD autoload loader,
# which only loads *-autoloads.el.  Generate this after the upstream build,
# which refuses to run if bbdb-autoloads.el exists.
post-build:
	${EMACS_CMD} -q --batch --eval '(loaddefs-generate \
		"${WRKSRC}/lisp" "${WRKSRC}/lisp/bbdb-autoloads.el" \
		(list "${WRKSRC}/lisp/bbdb-loaddefs.el"))'

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${BBDB_LISPDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/lisp/*.el ${STAGEDIR}${PREFIX}/${BBDB_LISPDIR}
	${INSTALL_DATA} ${WRKSRC}/doc/${PORTNAME}.info ${STAGEDIR}${PREFIX}/${INFO_PATH}
	${INSTALL_DATA} ${WRKSRC}/tex/bbdb.sty ${STAGEDIR}${DATADIR}
	${RM} ${STAGEDIR}${PREFIX}/${BBDB_LISPDIR}/bbdb-genloaddefs.el

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/doc/bbdb.pdf ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
