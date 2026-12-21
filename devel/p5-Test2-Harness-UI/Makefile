PORTNAME=	Test2-Harness-UI
PORTVERSION=	0.001001
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:EXODIST
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Web interface for viewing and inspecting yath test logs
WWW=		https://metacpan.org/dist/Test2-Harness-UI

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	p5-File-ShareDir-Install>=0.06:devel/p5-File-ShareDir-Install \
		${RUN_DEPENDS}
RUN_DEPENDS=	p5-Clone>=0:devel/p5-Clone \
		p5-Crypt-Eksblowfish>=0:security/p5-Crypt-Eksblowfish \
		p5-DBI>=0:databases/p5-DBI \
		p5-DBIx-QuickDB>=0.000067:databases/p5-DBIx-QuickDB \
		p5-DBIx-QuickORM>=0.000039:databases/p5-DBIx-QuickORM \
		p5-DateTime>=0:devel/p5-DateTime \
		p5-DateTime-TimeZone>=0:devel/p5-DateTime-TimeZone \
		p5-Email-Sender>=0:mail/p5-Email-Sender \
		p5-Email-Simple>=0:mail/p5-Email-Simple \
		p5-File-ShareDir>=0:devel/p5-File-ShareDir \
		p5-Importer>=0.025:devel/p5-Importer \
		p5-JSON-MaybeXS>=0:converters/p5-JSON-MaybeXS \
		p5-Object-HashBase>=0.009:devel/p5-Object-HashBase \
		p5-Parallel-Runner>=0:devel/p5-Parallel-Runner \
		p5-Plack>=0:www/p5-Plack \
		p5-Router-Simple>=0:www/p5-Router-Simple \
		p5-Scope-Guard>=0:devel/p5-Scope-Guard \
		p5-Starman>=0:www/p5-Starman \
		p5-Test-Simple>=1.302200:devel/p5-Test-Simple \
		p5-Test2-Harness>=1.000183:devel/p5-Test2-Harness \
		p5-Test2-Plugin-UUID>=0.003000:devel/p5-Test2-Plugin-UUID \
		p5-Text-Xslate>=0:textproc/p5-Text-Xslate \
		p5-Time-Elapsed>=0.33:devel/p5-Time-Elapsed \
		p5-UUID>=0.35:devel/p5-UUID
TEST_DEPENDS=	p5-HTTP-Tiny-UNIX>=0:www/p5-HTTP-Tiny-UNIX

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
