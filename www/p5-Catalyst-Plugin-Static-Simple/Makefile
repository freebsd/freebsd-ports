PORTNAME=	Catalyst-Plugin-Static-Simple
PORTVERSION=	0.37
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Make serving static pages painless
WWW=		https://metacpan.org/release/Catalyst-Plugin-Static-Simple

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Catalyst-Runtime>=5.80008:www/p5-Catalyst-Runtime \
		p5-MIME-Types>=2.03:mail/p5-MIME-Types \
		p5-Moose>=0:devel/p5-Moose \
		p5-namespace-autoclean>=0:devel/p5-namespace-autoclean

USES=		cpe perl5
CPE_VENDOR=	catalyst-plugin-static-simple_project
CPE_TARGET_SW=	perl
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
