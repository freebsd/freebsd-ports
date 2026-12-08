PORTNAME=	DBD-PgPP
PORTVERSION=	0.08
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Pure Perl PostgreSQL driver for the DBI
WWW=		https://metacpan.org/release/DBD-PgPP

BUILD_DEPENDS+=	p5-DBI>=0:databases/p5-DBI
RUN_DEPENDS+=	p5-DBI>=0:databases/p5-DBI

USES=		cpe perl5
USE_PERL5=	configure
CPE_VENDOR=	dbd\:\:pgpp_project
CPE_PRODUCT=	dbd\:\:pgpp

.include <bsd.port.mk>
