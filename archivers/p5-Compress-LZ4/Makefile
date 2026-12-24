PORTNAME=	Compress-LZ4
PORTVERSION=	0.25
CATEGORIES=	archivers perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Interface to the LZ4 (de)compressor
WWW=		https://metacpan.org/release/Compress-LZ4

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

USES=		perl5
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Compress/LZ4/LZ4.so

.include <bsd.port.mk>
