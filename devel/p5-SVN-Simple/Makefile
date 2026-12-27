PORTNAME=	SVN-Simple
PORTVERSION=	0.28
PORTREVISION=	4
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Simple interface to SVN::Delta::Editor
WWW=		https://metacpan.org/release/SVN-Simple

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

.if ${WITH_SUBVERSION_VER:U} == LTS
BUILD_RUN_DEPENDS=	p5-subversion-lts>=0:devel/p5-subversion
.else
BUILD_RUN_DEPENDS=	p5-subversion>=0:devel/p5-subversion
.endif

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
