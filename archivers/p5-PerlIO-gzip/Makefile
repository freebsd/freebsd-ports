PORTNAME=	PerlIO-gzip
PORTVERSION=	0.20
CATEGORIES=	archivers perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to provide a PerlIO layer to gzip/gunzip
WWW=		https://metacpan.org/release/PerlIO-gzip

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

USES=		perl5
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/PerlIO/gzip/gzip.so

.include <bsd.port.mk>
