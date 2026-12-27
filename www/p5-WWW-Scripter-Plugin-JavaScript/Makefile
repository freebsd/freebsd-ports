PORTNAME=	WWW-Scripter-Plugin-JavaScript
PORTVERSION=	0.009
PORTREVISION=	1
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	JavaScript plugin for WWW::Scripter
WWW=		https://metacpan.org/release/WWW-Scripter-Plugin-JavaScript

LICENSE=	Artistic-1.0-Perl GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-WWW-Scripter>0:www/p5-WWW-Scripter \
		p5-JE>0:www/p5-JE

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	yes

.include <bsd.port.mk>
