PORTNAME=	POE-Component-DebugShell
DISTVERSION=	1.412
PORTREVISION=	1
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SUNGO
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Interactive peeking into a running POE application
WWW=		https://metacpan.org/release/SUNGO/POE-Component-DebugShell-1.412

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-POE-API-Peek>=0:devel/p5-POE-API-Peek \
			p5-POE>=0:devel/p5-POE
TEST_DEPENDS=		p5-Test-Distribution>=0:devel/p5-Test-Distribution

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
