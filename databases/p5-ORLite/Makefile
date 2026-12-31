PORTNAME=	ORLite
PORTVERSION=	1.98
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:ADAMK
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl5 extremely light weight SQLite-specific ORM
WWW=		https://metacpan.org/release/ORLite

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-DBD-SQLite>=1.27:databases/p5-DBD-SQLite \
			p5-DBI>=1.60.7:databases/p5-DBI \
			p5-File-Remove>=1.40:devel/p5-File-Remove \
			p5-Params-Util>=0.33:devel/p5-Params-Util
TEST_DEPENDS=		p5-Class-XSAccessor>=0:devel/p5-Class-XSAccessor \
			p5-Test-Script>=1.06:devel/p5-Test-Script

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
