PORTNAME=	XML-XSLT
DISTVERSION=	0.48
PORTREVISION=	2
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl module for processing XSLT
WWW=		https://metacpan.org/release/XML-XSLT

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Incomplete pure-Perl XSLT (e.g. xsl:sort ignored), use textproc/p5-XML-LibXSLT instead
EXPIRATION_DATE=	2027-01-05

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-XML-DOM>=0:textproc/p5-XML-DOM

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
