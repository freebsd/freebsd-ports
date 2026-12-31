PORTNAME=	DBIWrapper
PORTVERSION=	0.30
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	SF
PKGNAMEPREFIX=	p5-
DISTNAME=	libdbiwrapper-perl-${PORTVERSION}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for generic DBI database access
WWW=		https://dbiwrapper.sourceforge.net/

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DateTime-HiRes>=0:devel/p5-DateTime-HiRes \
			p5-DBI>=0:databases/p5-DBI \
			p5-IO-Stringy>=0:devel/p5-IO-Stringy \
			p5-Spreadsheet-WriteExcel>=0:textproc/p5-Spreadsheet-WriteExcel \
			p5-XML-LibXML>=0:textproc/p5-XML-LibXML \
			p5-XML-SAX>=0:textproc/p5-XML-SAX
TEST_DEPENDS=		p5-DateTime>=0:devel/p5-DateTime \
			p5-DBD-Pg>=0:databases/p5-DBD-Pg

USES=		perl5 shebangfix
USE_PERL5=	configure

SHEBANG_FILES=	parse_test.pl

NO_ARCH=	yes

.include <bsd.port.mk>
