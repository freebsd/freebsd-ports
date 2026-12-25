PORTNAME=	starttls
DISTVERSION=	0.10
PORTREVISION=	38
CATEGORIES=	security
MASTER_SITES=	ftp://ftp.opaopa.org/pub/elisp/

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Simple wrapper program for STARTTLS on Emacs

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

DEPRECATED=	TLS 1.0-only helper for Emacs' starttls.el, cannot complete a handshake with current OpenSSL, Emacs has built-in GnuTLS
EXPIRATION_DATE=	2027-01-25

USES=		emacs gmake ssl

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--with-openssl=${OPENSSLBASE}

MAKE_ARGS+=	lispdir=${PREFIX}/${EMACS_SITE_LISPDIR}

CONFLICTS_INSTALL=	starttls-emacs_*

.include <bsd.port.pre.mk>

.if ${OPSYS} == FreeBSD
CFLAGS+=       -Wno-error=int-conversion
.endif

post-install:
	@${RM} ${STAGEDIR}${PREFIX}/${EMACS_SITE_LISPDIR}/starttls.elc

.include <bsd.port.post.mk>
