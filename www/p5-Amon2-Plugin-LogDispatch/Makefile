PORTNAME=	Amon2-Plugin-LogDispatch
PORTVERSION=	0.01
PORTREVISION=	3
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension of Log::Dispatch glue for Amon2
WWW=		https://metacpan.org/release/Amon2-Plugin-LogDispatch

DEPRECATED=	Depends on expiring www/p5-Amon2
EXPIRATION_DATE=2026-12-31

RUN_DEPENDS=	\
	p5-Amon2>=2.33:www/p5-Amon2 \
	p5-Log-Dispatch>0:devel/p5-Log-Dispatch
BUILD_DEPENDS=	${RUN_DEPENDS}
TEST_DEPENDS=	\
	p5-Test-Requires>0:devel/p5-Test-Requires

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
