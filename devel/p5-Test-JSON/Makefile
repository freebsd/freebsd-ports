PORTNAME=	Test-JSON
PORTVERSION=	0.11
PORTREVISION=	2
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Test JSON data
WWW=		https://metacpan.org/release/Test-JSON

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-JSON-Any>=1.20:converters/p5-JSON-Any \
			p5-Test-Differences>=0.47:devel/p5-Test-Differences

NO_ARCH=	yes
USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
