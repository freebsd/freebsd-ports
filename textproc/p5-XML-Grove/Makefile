PORTNAME=	XML-Grove
DISTVERSION=	0.46alpha
PORTREVISION=	2
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl-style XML objects
WWW=		https://metacpan.org/release/XML-Grove

LICENSE=	ART10

DEPRECATED=	1999 alpha built on the obsolete PerlSAX 1 API, use textproc/p5-XML-LibXML or textproc/p5-XML-Twig instead
EXPIRATION_DATE=	2027-01-12

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-libxml>=0:textproc/p5-libxml

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
