PORTNAME=	Metadata
DISTVERSION=	0.24
PORTREVISION=	2
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl implementation of Dublin Core compatible metadata
WWW=		https://metacpan.org/release/Metadata

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Implements metadata formats of defunct systems (Harvest SOIF, IAFA templates)
EXPIRATION_DATE=	2027-01-18

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-TimeDate>=0:devel/p5-TimeDate

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
