PORTNAME=	Bio-Das
PORTVERSION=	1.17
PORTREVISION=	4
CATEGORIES=	biology perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Client-side library for Distributed Genome Annotation System
WWW=		https://metacpan.org/release/Bio-Das

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-BioPerl>=0:biology/p5-BioPerl \
			p5-HTML-Parser>=3:www/p5-HTML-Parser \
			p5-libwww>=5:www/p5-libwww

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
