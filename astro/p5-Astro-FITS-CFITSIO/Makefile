PORTNAME=	Astro-FITS-CFITSIO
PORTVERSION=	1.18
PORTREVISION=	1
CATEGORIES=	astro perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for using the cfitsio library
WWW=		https://metacpan.org/release/Astro-FITS-CFITSIO

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

LIB_DEPENDS=	libcfitsio.so:astro/cfitsio
TEST_DEPENDS=	p5-Test-Simple>=1.302200:devel/p5-Test-Simple

USES=		localbase perl5
USE_PERL5=	configure

CONFIGURE_ENV=	CFITSIO=${LOCALBASE}

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Astro/FITS/CFITSIO/CFITSIO.so

.include <bsd.port.mk>
