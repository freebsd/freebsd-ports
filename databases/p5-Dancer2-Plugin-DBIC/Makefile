PORTNAME=	Dancer2-Plugin-DBIC
PORTVERSION=	0.0100
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	DBIx::Class interface for Dancer2 applications
WWW=		https://github.com/ironcamel/Dancer2-Plugin-DBIC

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Dancer2>=0.153002:www/p5-Dancer2 \
			p5-DBICx-Sugar>=0:databases/p5-DBICx-Sugar \
			p5-DBIx-Class-Schema-Loader>=0.07002:databases/p5-DBIx-Class-Schema-Loader \
			p5-DBIx-Class>=0:databases/p5-DBIx-Class
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
