PORTNAME=	Benchmark-Timer
DISTVERSION=	0.7400
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:DCOPPIT
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Code benchmarking tool
WWW=		https://metacpan.org/release/Benchmark-Timer

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	p5-Module-Install>0:devel/p5-Module-Install \
		p5-URI>=0:net/p5-URI

USES=		perl5 shebangfix
USE_PERL5=	configure

SHEBANG_FILES=	delta.pl

NO_ARCH=	yes

OPTIONS_DEFINE=	SAMPLE
OPTIONS_DEFAULT=	SAMPLE

SAMPLE_DESC=	Statistical Sampling Support

SAMPLE_BUILD_DEPENDS=	p5-Statistics-TTest>1:math/p5-Statistics-TTest

.include <bsd.port.mk>
