PORTNAME=	Alien-cmake3
PORTVERSION=	0.10
PORTREVISION=	1
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Find, download, or build CMake v3 or better
WWW=		https://metacpan.org/dist/Alien-cmake3

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BROKEN=			Fails to build with CMake 4
DEPRECATED=		Does not work with CMake 4
EXPIRATION_DATE=	2027-01-30

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	cmake:devel/cmake-core \
		p5-Alien-Build>=1.19:devel/p5-Alien-Build
TEST_DEPENDS=	p5-Test-Simple>=1.302200:devel/p5-Test-Simple

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
