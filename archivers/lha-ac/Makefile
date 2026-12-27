PORTNAME=	lha
PORTVERSION=	1.14i.20261125
CATEGORIES=	archivers
PKGNAMESUFFIX=	-ac

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Archive files using LZSS and Huffman compression (.lzh files)
WWW=		https://github.com/jca02266/lha

# Converted from RESTRICTED
LICENSE=	LHA
LICENSE_NAME=	LHA
LICENSE_TEXT=	See https://packages.debian.org/changelogs/pool/non-free/l/lha/current/copyright for Japanese (original) and English (translated) license statement
LICENSE_PERMS=	dist-mirror auto-accept

USES=		autoreconf cpe
CPE_VENDOR=	tsugio_okamoto

USE_GITHUB=	yes
GH_ACCOUNT=	jca02266
GH_TAGNAME=	a1df017f297c4092dfab1deaf76340d014b765c7

GNU_CONFIGURE=	yes

TEST_TARGET=	check

PLIST_FILES=	bin/lha-ac
PORTDOCS=	README.md

OPTIONS_DEFINE=		DOCS MANPAGES NLS
OPTIONS_DEFAULT=	MANPAGES

MANPAGES_PLIST_FILES=	share/man/ja/man1/lha-ac.1.gz \
			share/man/man1/lha-ac.1.gz

NLS_CONFIGURE_ON=	--enable-multibyte-filename=auto
NLS_CONFIGURE_OFF=	--disable-multibyte-filename

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/src/lha ${STAGEDIR}${PREFIX}/bin/lha-ac

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

do-install-MANPAGES-on:
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/man/ja/man1
	${INSTALL_MAN} ${WRKSRC}/man/lha.1 ${STAGEDIR}${PREFIX}/share/man/man1/lha-ac.1
	${INSTALL_MAN} ${WRKSRC}/man/lha.n ${STAGEDIR}${PREFIX}/share/man/ja/man1/lha-ac.1

.include <bsd.port.mk>
