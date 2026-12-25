PORTNAME=	Geo-Cache
DISTVERSION=	0.28
CATEGORIES=	misc perl5 geography
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:RBOW
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Object interface for GPS waypoints
WWW=		https://metacpan.org/release/Geo-Cache

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Time-modules>=0:devel/p5-Time-modules \
		p5-XML-Simple>=0:textproc/p5-XML-Simple

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
