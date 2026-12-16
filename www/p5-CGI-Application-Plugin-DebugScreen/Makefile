PORTNAME=	CGI-Application-Plugin-DebugScreen
DISTVERSION=	1.00
PORTREVISION=	2
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	DebugScreen support for CGI::Application
WWW=		https://metacpan.org/release/CGI-Application-Plugin-DebugScreen

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Non-functional as required www/p5-CGI-Application-Plugin-ViewCode no longer compiles
EXPIRATION_DATE=	2027-01-02

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-CGI-Application>=0:www/p5-CGI-Application \
		p5-HTML-Template>=0:www/p5-HTML-Template \
		p5-CGI-Application-Plugin-ViewCode>=0:www/p5-CGI-Application-Plugin-ViewCode \
		p5-Devel-StackTrace>=0:devel/p5-Devel-StackTrace \
		p5-UNIVERSAL-require>=0:devel/p5-UNIVERSAL-require

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
