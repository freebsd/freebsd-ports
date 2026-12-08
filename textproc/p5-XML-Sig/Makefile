PORTNAME=	XML-Sig
PORTVERSION=	0.74
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:TIMLEGGE
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Toolkit to help sign and verify XML Digital Signatures
WWW=		https://metacpan.org/dist/XML-Sig

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Class-Accessor>=0:devel/p5-Class-Accessor \
		p5-Crypt-OpenSSL-Bignum>=0:security/p5-Crypt-OpenSSL-Bignum \
		p5-Crypt-OpenSSL-X509>=0:security/p5-Crypt-OpenSSL-X509 \
		p5-CryptX>=0.036:security/p5-CryptX \
		p5-Try-Tiny>=0:lang/p5-Try-Tiny \
		p5-URI>=0:net/p5-URI \
		p5-XML-LibXML>=0:textproc/p5-XML-LibXML
TEST_DEPENDS=	p5-Crypt-OpenSSL-Guess>=0:security/p5-Crypt-OpenSSL-Guess \
		p5-File-Which>=0:sysutils/p5-File-Which \
		p5-Import-Into>=0:devel/p5-Import-Into \
		p5-Path-Tiny>=0:devel/p5-Path-Tiny \
		p5-Test-Exception>=0:devel/p5-Test-Exception \
		p5-Test-Lib>=0:devel/p5-Test-Lib

USES=		cpe perl5
USE_PERL5=	configure
CPE_VENDOR=	xml\:\:sig_project
CPE_PRODUCT=	xml\:\:sig
CPE_TARGET_SW=	perl

NO_ARCH=	yes

.include <bsd.port.mk>
