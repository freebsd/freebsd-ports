PORTNAME=	CLI-Simple
DISTVERSION=	2.7.1
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:BIGFOOT
PKGNAMEPREFIX=	p5-

MAINTAINER=	einar@isnic.is
COMMENT=	Minimalist object oriented base class for CLI applications
WWW=		https://metacpan.org/pod/CLI::Simple

LICENSE=	Artistic-1.0-Perl GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_DEPENDS=	p5-File-ShareDir-Install>0:devel/p5-File-ShareDir-Install
RUN_DEPENDS=	p5-Class-Accessor>=0.51:devel/p5-Class-Accessor \
		p5-File-ShareDir>=1.118:devel/p5-File-ShareDir \
		p5-File-Which>=1.27:sysutils/p5-File-Which \
		p5-IO-Interactive>=1.027:devel/p5-IO-Interactive \
		p5-JSON>=4.10:converters/p5-JSON \
		p5-Readonly>=2.05:devel/p5-Readonly \
		p5-Role-Tiny>=2.002005:devel/p5-Role-Tiny \
		p5-YAML-Tiny>=1.76:textproc/p5-YAML-Tiny
TEST_DEPENDS=	p5-Role-Tiny>=2.002004:devel/p5-Role-Tiny \
		p5-Test-Exit>=0.11:devel/p5-Test-Exit \
		p5-Test-Output>=1.036:devel/p5-Test-Output \
		p5-YAML-Tiny>=1.76:textproc/p5-YAML-Tiny

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

post-extract:
	${RM} ${WRKSRC}/postamble

.include <bsd.port.mk>
