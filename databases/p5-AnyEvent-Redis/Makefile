PORTNAME=	AnyEvent-Redis
PORTVERSION=	0.24
PORTREVISION=	3
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:DGL
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Non-blocking Redis client written in Perl
WWW=		https://metacpan.org/release/AnyEvent-Redis

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-AnyEvent>=0:devel/p5-AnyEvent \
			p5-Try-Tiny>=0:lang/p5-Try-Tiny
TEST_DEPENDS=		p5-Test-Simple>=0.88:devel/p5-Test-Simple \
			p5-Test-TCP>=1.03:devel/p5-Test-TCP \
			redis>=0:databases/redis

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
