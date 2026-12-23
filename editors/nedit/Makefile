PORTNAME=	nedit
DISTVERSION=	5.8.1
CATEGORIES=	editors
MASTER_SITES=	SF/${PORTNAME}/${PORTNAME}-source/
DISTFILES=	nedit-${DISTVERSION}-src.tar.bz2

MAINTAINER=	mce@FreeBSD.org
COMMENT=	X11/Motif GUI text editor for programs and plain text files
WWW=		https://sourceforge.net/projects/nedit/

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/COPYRIGHT

USES=		motif perl5 xorg
USE_PERL5=	build
USE_XORG=	ice sm x11 xext xt
ALL_TARGET=	freebsd docs

PLIST_FILES=	bin/nclient \
		bin/nedit \
		share/man/man1/nclient.1.gz \
		share/man/man1/nedit.1.gz

PORTDOCS=	NEdit.ad nedit.html

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S,^,${WRKSRC}/doc/,} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
