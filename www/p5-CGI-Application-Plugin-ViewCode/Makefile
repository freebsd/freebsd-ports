PORTNAME=	CGI-Application-Plugin-ViewCode
DISTVERSION=	1.02
PORTREVISION=	2
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	View the source of the running application
WWW=		https://metacpan.org/release/CGI-Application-Plugin-ViewCode

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Fails to compile on perl >= 5.18
EXPIRATION_DATE=	2027-01-05

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-CGI-Application>=0:www/p5-CGI-Application \
		p5-CGI-Application-Plugin-Forward>=0:www/p5-CGI-Application-Plugin-Forward \
		p5-Syntax-Highlight-Perl-Improved>=0:textproc/p5-Syntax-Highlight-Perl-Improved \
		p5-Pod-Xhtml>=0:textproc/p5-Pod-Xhtml \
		p5-Test-LongString>=0:devel/p5-Test-LongString

USES=		perl5
USE_PERL5=	modbuild

.include <bsd.port.mk>
