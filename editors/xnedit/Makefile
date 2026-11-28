PORTNAME=	xnedit
DISTVERSION=	1.6.3
CATEGORIES=	editors
MASTER_SITES=	https://github.com/unixwork/xnedit/releases/download/v${DISTVERSION}/

MAINTAINER=	mce@FreeBSD.org
COMMENT=	Fast and classic X11 text editor, based on NEdit
WWW=		https://unixwork.de/projekte/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libfontconfig.so:x11-fonts/fontconfig

USES=		desktop-file-utils iconv:wchar_t motif pkgconfig
USE_XORG=	ice sm x11 xext xft xorgproto xrender xt

ALL_TARGET=	freebsd
INSTALL_TARGET=	install PREFIX=${PREFIX}

PORTDOCS=	NEdit.ad xnedit.html xnedit.txt

OPTIONS_DEFINE=	DOCS

post-install:
	${INSTALL_MAN} ${WRKSRC}/doc/xnc.man \
		${STAGEDIR}${MANDIRS}/man1/xnc.1
	${INSTALL_MAN} ${WRKSRC}/doc/xnedit.man \
		${STAGEDIR}${MANDIRS}/man1/xnedit.1
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/xnc \
		${STAGEDIR}${PREFIX}/bin/xnedit

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S,^,${WRKSRC}/doc/,} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
