PORTNAME=	cpan-upload-http
PORTVERSION=	2.4
PORTREVISION=	1
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:BRADFITZ

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl script to upload one or more files to CPAN, using PAUSE
WWW=		https://metacpan.org/release/BRADFITZ/cpan-upload-http-2.4

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-AppConfig-Std>=1.05:devel/p5-AppConfig-Std \
			p5-libwww>0:www/p5-libwww \
			p5-Term-ReadKey>0:devel/p5-Term-ReadKey

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
