PORTNAME=	Data-AMF
PORTVERSION=	0.09
PORTREVISION=	1
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to serialize, deserialize AMF data
WWW=		https://metacpan.org/release/Data-AMF

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Any-Moose>0:devel/p5-Any-Moose \
			p5-DateTime>0:devel/p5-DateTime \
			p5-UNIVERSAL-require>0:devel/p5-UNIVERSAL-require \
			p5-XML-LibXML>0:textproc/p5-XML-LibXML

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
