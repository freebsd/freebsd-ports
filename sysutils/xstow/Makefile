PORTNAME=	xstow
PORTVERSION=	1.1.1
PORTREVISION=	1
CATEGORIES=	sysutils
MASTER_SITES=	https://github.com/majorkingleo/xstow/releases/download/${PORTVERSION}/

MAINTAINER=	alexey@pentode.fi
COMMENT=	Enhanced replacement for GNU stow written in C++
WWW=		https://github.com/majorkingleo/xstow

LICENSE=	GPL-2.0-or-later

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share

.if defined(WITH_DEBUG)
CONFIGURE_ARGS+=	--enable-debug
.endif

PLIST_FILES=	bin/merge-info \
		bin/xstow \
		share/man/man1/merge-info.1.gz \
		share/man/man1/xstow.1.gz \
		share/man/man5/xstow.ini.5.gz
PORTDOCS=	AUTHORS ChangeLog NEWS README TODO xstow.html xstow.ini \
		xstow.ini.html

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	${INSTALL_DATA} ${PORTDOCS:M[ACNRT]*:S|^|${WRKSRC}/|} \
		${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
