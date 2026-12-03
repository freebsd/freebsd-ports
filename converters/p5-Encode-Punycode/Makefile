PORTNAME=	Encode-Punycode
DISTVERSION=	1.002
PORTREVISION=	1
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Encode plugin for Punycode
WWW=		https://metacpan.org/release/Encode-Punycode

LICENSE=	GPLv1

DEPRECATED=	Thin wrapper around Net::IDN::Punycode, use textproc/p5-Net-IDN-Encode instead
EXPIRATION_DATE=	2027-01-02

BUILD_DEPENDS=	${RUN_DEPENDS} \
		p5-Test-NoWarnings>=0:devel/p5-Test-NoWarnings
RUN_DEPENDS=	p5-Net-IDN-Encode>=0:textproc/p5-Net-IDN-Encode

USES=		perl5
USE_PERL5=	modbuild
NO_ARCH=	yes

.include <bsd.port.mk>
