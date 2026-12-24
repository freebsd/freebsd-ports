PORTNAME=	Astro-SIMBAD
PORTVERSION=	2.0.0
PORTREVISION=	2
CATEGORIES=	astro perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	OO Perl interface to the SIMBAD astronomical database
WWW=		http://www.estar.org.uk/

LICENSE=	GPL-2.0-or-later

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-HTML-Parser>=3.36:www/p5-HTML-Parser \
		p5-HTML-Tree>=3.17:www/p5-HTML-Tree \
		p5-libwww>=5.53:www/p5-libwww

NO_ARCH=	yes
USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
