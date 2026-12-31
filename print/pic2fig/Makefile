PORTNAME=	pic2fig
DISTVERSION=	1.4
PORTREVISION=	4
CATEGORIES=	print
MASTER_SITES=	XCONTRIB/utilities

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Pic format to fig format converter

DEPRECATED=	Segfaults on any labelled object, 1990s code, draw with graphics/xfig or use groff pic directly
EXPIRATION_DATE=2027-01-31

USES=		tar:Z

CFLAGS+=	-Wno-return-type

WRKSRC=		${WRKDIR}/${PORTNAME}

PLIST_FILES=	bin/pic2fig share/man/man1/pic2fig.1.gz

.include <bsd.port.pre.mk>

.if ${OPSYS} == FreeBSD
CFLAGS+=	-Wno-error=int-conversion
.endif

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/pic2fig ${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${WRKSRC}/pic2fig.1 ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.post.mk>
