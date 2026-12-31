PORTNAME=	Test-mysqld
PORTVERSION=	1.0030
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for mysqld test runner
WWW=		https://metacpan.org/release/Test-mysqld

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Class-Accessor-Lite>=0:devel/p5-Class-Accessor-Lite \
			p5-DBI>=0:databases/p5-DBI \
			p5-File-Copy-Recursive>=0:devel/p5-File-Copy-Recursive
TEST_DEPENDS=		p5-Test-SharedFork>=0:devel/p5-Test-SharedFork

USES=		mysql perl5
USE_PERL5=	modbuildtiny

NO_ARCH=	yes

OPTIONS_DEFAULT=	MYSQL
OPTIONS_SINGLE=		DB
OPTIONS_SINGLE_DB=	MARIADB MYSQL
MARIADB_DESC=		MariaDB database support

MARIADB_BUILD_RUN_DEPENDS=	p5-DBD-MariaDB>=0:databases/p5-DBD-MariaDB
MYSQL_BUILD_RUN_DEPENDS=	${DBD_MYSQL}

.include <bsd.port.mk>
