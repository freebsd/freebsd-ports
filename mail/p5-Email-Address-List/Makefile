PORTNAME=	Email-Address-List
PORTVERSION=	0.07
CATEGORIES=	mail perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:BPS
PKGNAMEPREFIX=	p5-

MAINTAINER=	matthew@FreeBSD.org
COMMENT=	RFC-close address list parsing
WWW=		https://metacpan.org/release/Email-Address-List

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Email-Address>0:mail/p5-Email-Address

NO_ARCH=	yes

USES=		cpe perl5
CPE_VENDOR=	email\:\:address\:\:list_project
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
USE_PERL5=	configure

.include <bsd.port.mk>
