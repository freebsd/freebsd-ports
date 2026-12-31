PORTNAME=	DBIx-Class-UUIDColumns
PORTVERSION=	0.02006
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl module implementing implicit UUID columns
WWW=		https://metacpan.org/release/DBIx-Class-UUIDColumns

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Class-Accessor-Grouped>=0:devel/p5-Class-Accessor-Grouped \
			p5-Data-UUID>=0:devel/p5-Data-UUID \
			p5-DBD-SQLite>=1.11:databases/p5-DBD-SQLite \
			p5-DBIx-Class>=0.07005:databases/p5-DBIx-Class

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
