PORTNAME=	GitDDL-Migrator
PORTVERSION=	0.08
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SONGMU
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to extended p5-GitDDL
WWW=		https://metacpan.org/release/GitDDL-Migrator

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-GitDDL>=0.03:databases/p5-GitDDL \
			p5-Mouse>0:devel/p5-Mouse \
			p5-SQL-Translator>0:databases/p5-SQL-Translator

USES=		perl5
USE_PERL5=	modbuildtiny
NO_ARCH=	YES

.include <bsd.port.mk>
