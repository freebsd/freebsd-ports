PORTNAME=	Astro-Constants
DISTVERSION=	0.1500
CATEGORIES=	astro perl5 science
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:DUFFEE
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-${PORTVERSION:C|00$||}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Physical constants for use in astronomy
WWW=		https://metacpan.org/release/Astro-Constants

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

TEST_DEPENDS=	p5-Test-Number-Delta>=0:devel/p5-Test-Number-Delta

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
