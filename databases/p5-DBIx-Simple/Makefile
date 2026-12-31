PORTNAME=	DBIx-Simple
PORTVERSION=	1.37
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Simplified object oriented interface to Perl DBI
WWW=		https://metacpan.org/release/DBIx-Simple

BUILD_RUN_DEPENDS=	${TEST_DEPENDS} \
			p5-DBI>=1.21:databases/p5-DBI
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

OPTIONS_DEFINE=		DBIX_XHTML_TABLE SQL_ABSTRACT SQL_INTERP TEXT_TABLE
DBIX_XHTML_TABLE_DESC=	Create XHTML tables from SQL queries
SQL_ABSTRACT_DESC=	Generate SQL from Perl data structures
SQL_INTERP_DESC=	Interpolate Perl variables into SQL
TEXT_TABLE_DESC=	Create plain text table from data

DBIX_XHTML_TABLE_BUILD_RUN_DEPENDS=	p5-DBIx-XHTML_Table>=0:databases/p5-DBIx-XHTML_Table
SQL_ABSTRACT_BUILD_RUN_DEPENDS=		p5-SQL-Abstract>=0:databases/p5-SQL-Abstract
SQL_INTERP_BUILD_RUN_DEPENDS=		p5-SQL-Interp>=0:databases/p5-SQL-Interp
TEXT_TABLE_BUILD_RUN_DEPENDS=		p5-Text-Table>=0:textproc/p5-Text-Table

.include <bsd.port.mk>
