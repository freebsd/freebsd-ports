PORTNAME=	Net-Netmask
PORTVERSION=	2.0003
CATEGORIES=	net-mgmt perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl module to parse, manipulate, and lookup IP network blocks
WWW=		https://metacpan.org/release/Net-Netmask

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

TEST_DEPENDS=	p5-Test-UseAllModules>=0:devel/p5-Test-UseAllModules \
		p5-Test-Simple>=1.302200:devel/p5-Test-Simple

USES=		cpe perl5
CPE_VENDOR=	net\:\:netmask_project
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
