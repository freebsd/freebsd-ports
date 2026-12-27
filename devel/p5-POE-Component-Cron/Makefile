PORTNAME=	POE-Component-Cron
PORTVERSION=	0.021
PORTREVISION=	2
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Schedule POE Events using a cron spec
WWW=		https://metacpan.org/release/POE-Component-Cron

BUILD_RUN_DEPENDS=	p5-DateTime-Event-Cron>=0:devel/p5-DateTime-Event-Cron \
			p5-DateTime-Event-Random>=0:devel/p5-DateTime-Event-Random \
			p5-POE-Component-Schedule>=0:devel/p5-POE-Component-Schedule \
			p5-POE>=0:devel/p5-POE

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
