PORTNAME=	Term-EditLine
PORTVERSION=	0.12
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:PLICEASE
PKGNAMEPREFIX=	p5-

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Perl interface to the NetBSD editline library
WWW=		https://metacpan.org/release/Term-EditLine

LICENSE=	Artistic-1.0-Perl GPL-1.0-or-later
LICENSE_COMB=	dual

USES=		libedit perl5 pkgconfig
USE_PERL5=	configure

post-configure:
	@${REINPLACE_CMD} \
		-e 's|\(iv_return.*\)\(EL_BUILTIN_GETCFN\)|\1(IV)\2|' \
		${WRKSRC}/const-c.inc

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Term/EditLine/EditLine.so

.include <bsd.port.mk>
