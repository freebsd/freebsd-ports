PORTNAME=	LWP-Protocol-https
PORTVERSION=	6.17
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:OALDERS
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Provide https support for LWP::UserAgent
WWW=		https://metacpan.org/release/LWP-Protocol-https

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-IO-Socket-SSL>=1.970:security/p5-IO-Socket-SSL \
		p5-Net-HTTP>=6:net/p5-Net-HTTP \
		p5-libwww>=6.06:www/p5-libwww
TEST_DEPENDS=	p5-Test-Needs>=0.002010:devel/p5-Test-Needs

USES=		cpe perl5
USE_PERL5=	configure
CPE_VENDOR=	lwp\:\:protocol\:\:https_project
CPE_PRODUCT=	lwp\:\:protocol\:\:https

NO_ARCH=	yes

.include <bsd.port.mk>
