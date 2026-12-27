PORTNAME=	gifsicle
DISTVERSION=	1.100
CATEGORIES=	graphics
MASTER_SITES=	https://www.lcdf.org/gifsicle/

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Manipulates GIF images and animations
WWW=		https://www.lcdf.org/gifsicle/ \
		https://github.com/kohler/gifsicle

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

FLAVORS=		x11 nox11
FLAVOR?=		${FLAVORS:[1]}
nox11_PKGNAMESUFFIX=	-nox11

USES=		cpe shebangfix

CPE_VENDOR=	lcdf

SHEBANG_FILES=	test/testie

GNU_CONFIGURE=	yes

TEST_TARGET=	check

PORTDOCS=	NEWS.md README.md
PLIST_FILES=	bin/gifdiff \
		bin/gifsicle \
		share/man/man1/gifdiff.1.gz \
		share/man/man1/gifsicle.1.gz

.if ${FLAVOR} == x11
USES+=			xorg
USE_XORG=		ice sm x11
CONFIGURE_ARGS=		--with-x
PLIST_FILES+=		bin/gifview \
			share/man/man1/gifview.1.gz
CONFLICTS_INSTALL=	gifsicle-nox11
.else
CONFIGURE_ARGS=		--disable-gifview
CONFLICTS_INSTALL=	gifsicle
.endif

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
