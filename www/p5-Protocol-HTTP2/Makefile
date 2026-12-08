PORTNAME=	Protocol-HTTP2
PORTVERSION=	1.14
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:CRUX
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	HTTP/2 protocol implementation
WWW=		https://metacpan.org/release/Protocol-HTTP2

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-AnyEvent>=0,1:devel/p5-AnyEvent \
		p5-Net-SSLeay>=1.45:security/p5-Net-SSLeay
TEST_DEPENDS=	p5-Test-LeakTrace>=0:devel/p5-Test-LeakTrace \
		p5-Test-TCP>=0:devel/p5-Test-TCP

USES=		cpe perl5
CPE_VENDOR=	crux
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	modbuildtiny

NO_ARCH=	yes

.include <bsd.port.mk>
