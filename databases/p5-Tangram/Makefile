PORTNAME=	Tangram
PORTVERSION=	2.12
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Orthogonal Object Persistence in Relational Databases
WWW=		https://metacpan.org/release/Tangram

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_RUN_DEPENDS=	p5-Class-Date>=0:devel/p5-Class-Date \
			p5-Data-Lazy>=0.6:devel/p5-Data-Lazy \
			p5-DBI>=0:databases/p5-DBI \
			p5-Set-Object>=1.1:devel/p5-Set-Object

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
