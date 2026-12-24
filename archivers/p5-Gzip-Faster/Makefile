PORTNAME=	Gzip-Faster
PORTVERSION=	0.23
CATEGORIES=	archivers perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:BKB
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Simple and fast gzip and gunzip
WWW=		https://metacpan.org/release/Gzip-Faster

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

TEST_DEPENDS=	p5-Digest-CRC>=0:security/p5-Digest-CRC \
		p5-Image-PNG-Libpng>=0:graphics/p5-Image-PNG-Libpng

USES=		perl5
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Gzip/Faster/Faster.so

.include <bsd.port.mk>
