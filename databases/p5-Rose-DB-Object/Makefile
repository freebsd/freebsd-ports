PORTNAME=	Rose-DB-Object
DISTVERSION=	0.8150
PORTEPOCH=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:JSIRACUSA
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-${PORTVERSION:C/0$//}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Extensible, high performance RDBMS-OO mapper
WWW=		https://metacpan.org/release/Rose-DB-Object

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Bit-Vector>=0:math/p5-Bit-Vector \
			p5-Clone>=0.29:devel/p5-Clone \
			p5-DateTime>=0:devel/p5-DateTime \
			p5-DBI>=1.400:databases/p5-DBI \
			p5-List-MoreUtils>=0:lang/p5-List-MoreUtils \
			p5-Rose-DateTime>=0.532,1:devel/p5-Rose-DateTime \
			p5-Rose-DB>=0.763,1:databases/p5-Rose-DB \
			p5-Rose-Object>=0.854:devel/p5-Rose-Object \
			p5-Time-Clock>=1:devel/p5-Time-Clock
TEST_DEPENDS=		p5-Test-Memory-Cycle>=0:devel/p5-Test-Memory-Cycle

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
