PORTNAME=	identify
DISTVERSION=	0.7
PORTREVISION=	1
CATEGORIES=	security
MASTER_SITES=	https://ftp.nluug.nl/pub/security/coast/daemons/pidentd/tools/

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Client side ident protocol daemon wrapper
WWW=		https://ftp.nluug.nl/pub/security/coast/daemons/pidentd/tools/

LICENSE=	PD

DEPRECATED=	RFC 1413 ident logging wrapper for inetd, ident is obsolete, upstream gone since the 1990s
EXPIRATION_DATE=2027-01-29

BUILD_DEPENDS=	${LOCALBASE}/lib/libident.a:security/libident

PLIST_FILES=	libexec/identify
PORTDOCS=	README

OPTIONS_DEFINE=	DOCS

.include <bsd.port.pre.mk>

.if ${OPSYS} == FreeBSD
CFLAGS+=	-Wno-error=int-conversion
.endif

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/identify ${STAGEDIR}${PREFIX}/libexec

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README ${STAGEDIR}${DOCSDIR}

.include <bsd.port.post.mk>
