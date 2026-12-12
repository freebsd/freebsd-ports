PORTNAME=	slump
DISTVERSION=	0.003.02
PORTREVISION=	1
CATEGORIES=	games
MASTER_SITES=	http://www.samiam.org/slump/old/slump/

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Fork of SLIGE that is optimized for making FreeDoom maps
WWW=		https://www.samiam.org/slump.html

LICENSE=	GPLv2+

DEPRECATED=	Crashes on every run (pointer truncation), upstream retired in favour of OBLIGE forks, use games/oblige instead
EXPIRATION_DATE=2026-01-12

USES=	tar:bzip2

MAKE_ARGS=	FLAGS="${CFLAGS}"

PLIST_FILES=	bin/${PORTNAME}
PORTDOCS=	README

OPTIONS_DEFINE=	DOCS

.include <bsd.port.options.mk>

.if ${OPSYS} == FreeBSD
CFLAGS+=	-Wno-error=int-conversion
.endif

do-install:
	(cd ${WRKSRC} && ${INSTALL_PROGRAM} ${PORTNAME} ${STAGEDIR}${PREFIX}/bin)
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	(cd ${WRKSRC} && ${INSTALL_DATA} README ${STAGEDIR}${DOCSDIR})

.include <bsd.port.mk>
