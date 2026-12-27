PORTNAME=	Audio-Musepack
PORTVERSION=	1.0.1
PORTREVISION=	1
CATEGORIES=	audio perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Interface to Musepack file information and APE tag fields
WWW=		https://metacpan.org/release/Audio-Musepack

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Audio-Scan>=0.85:audio/p5-Audio-Scan \
			p5-MP3-Info>=1.20:audio/p5-MP3-Info

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	yes

.include <bsd.port.mk>
