PORTNAME=	DBIx-Class-InflateColumn-FS
PORTVERSION=	0.01007
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to {in,de}flate columns to Path::Class::File objects
WWW=		https://metacpan.org/release/DBIx-Class-InflateColumn-FS

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBIx-Class-UUIDColumns>=0.02005:databases/p5-DBIx-Class-UUIDColumns \
			p5-DBIx-Class>=0.08:databases/p5-DBIx-Class \
			p5-Path-Class>0:devel/p5-Path-Class
TEST_DEPENDS=		p5-DBICx-TestDatabase>=0:databases/p5-DBICx-TestDatabase

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
