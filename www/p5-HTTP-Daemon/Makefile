PORTNAME=	HTTP-Daemon
PORTVERSION=	6.17
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:OALDERS
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Simple HTTP server class
WWW=		https://metacpan.org/release/HTTP-Daemon

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENCE

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-HTTP-Date>=6:www/p5-HTTP-Date \
		p5-HTTP-Message>=6:www/p5-HTTP-Message \
		p5-LWP-MediaTypes>=6:www/p5-LWP-MediaTypes
TEST_DEPENDS=	p5-Test-Needs>=0:devel/p5-Test-Needs

USES=		cpe perl5
CPE_VENDOR=	http\:\:daemon_project
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
USE_PERL5=	modbuildtiny

NO_ARCH=	yes

.include <bsd.port.mk>
