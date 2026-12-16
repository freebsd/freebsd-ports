PORTNAME=	Apache-SessionX
PORTVERSION=	2.01
PORTREVISION=	1
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Extented persistence framework for session data
WWW=		https://metacpan.org/release/Apache-SessionX

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Apache-Session>=0:www/p5-Apache-Session

USES=		cpe perl5
CPE_VENDOR=	grichter
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	configure
CONFIGURE_ARGS=	</dev/null

.include <bsd.port.mk>
