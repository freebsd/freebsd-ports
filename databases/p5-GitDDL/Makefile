PORTNAME=	GitDDL
PORTVERSION=	0.03
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:TYPESTER
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for database migration utility by git managed sql
WWW=		https://metacpan.org/release/GitDDL

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-DBI>0:databases/p5-DBI \
			p5-Git-Repository>0:devel/p5-Git-Repository \
			p5-Mouse>0:devel/p5-Mouse \
			p5-SQL-Translator>=0.11016:databases/p5-SQL-Translator

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	YES

.include <bsd.port.mk>
