PORTNAME=	WWW-DHL
DISTVERSION=	0.03
PORTREVISION=	2
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SEPP
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl module for the DHL online tracking service
WWW=		https://metacpan.org/release/SEPP/WWW-DHL-0.03

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-HTML-Parser>=0:www/p5-HTML-Parser \
			p5-HTML-TokeParser-Simple>=0:www/p5-HTML-TokeParser-Simple \
			p5-libwww>=0:www/p5-libwww

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
