PORTNAME=	DBIx-Class-BitField
PORTVERSION=	0.13
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Store multiple boolean fields in one integer field
WWW=		https://metacpan.org/release/DBIx-Class-BitField

LICENSE=	BSD-3-Clause

BUILD_RUN_DEPENDS=	p5-DBIx-Class>=0:databases/p5-DBIx-Class
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite \
			p5-File-Find-Rule>=0:devel/p5-File-Find-Rule

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
