PORTNAME=	autorespond
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.9
CATEGORIES=	mail

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Simple autoresponder for qmail
WWW=		https://github.com/sagredo-dev/autorespond

USES=		gmake

USE_GITHUB=	yes
GH_ACCOUNT=	sagredo-dev

MAKE_ARGS=	CC="${CC}" CFLAGS="${CFLAGS}" LIBS="${LDFLAGS}" OPTS=

PLIST_FILES=	bin/autorespond share/man/man1/autorespond.1.gz

.if defined(WITHOUT_MDOC_MANPAGE)
AR_MANPAGE=	${WRKSRC}/autorespond.1
.else
AR_MANPAGE=	${FILESDIR}/autorespond.1
.endif

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/autorespond ${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${AR_MANPAGE} ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
