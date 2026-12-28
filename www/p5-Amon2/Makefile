PORTNAME=	Amon2
DISTVERSION=	6.19
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:TOKUHIROM
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for lightweight web application framework
WWW=		https://metacpan.org/release/Amon2

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Depends on expired www/p5-HTTP-Session2
EXPIRATION_DATE=	2026-12-31

BUILD_RUN_DEPENDS=	p5-File-Copy-Recursive>=0:devel/p5-File-Copy-Recursive \
			p5-File-ShareDir>=0:devel/p5-File-ShareDir \
			p5-Hash-MultiValue>=0:devel/p5-Hash-MultiValue \
			p5-HTML-FillInForm-Lite>=0:www/p5-HTML-FillInForm-Lite \
			p5-HTTP-Message>=0:www/p5-HTTP-Message \
			p5-HTTP-Session2>=0:www/p5-HTTP-Session2 \
			p5-JSON>=2:converters/p5-JSON \
			p5-Module-CPANfile>=0.9020:devel/p5-Module-CPANfile \
			p5-Plack-Middleware-Session>=0:www/p5-Plack-Middleware-Session \
			p5-Plack>=0.9982:www/p5-Plack \
			p5-Router-Boom>=0.07:www/p5-Router-Boom \
			p5-Text-Xslate>=2.0010:textproc/p5-Text-Xslate \
			p5-Try-Tiny>=0.06:lang/p5-Try-Tiny \
			p5-URI>=1.54:net/p5-URI
TEST_DEPENDS=		p5-App-cpanminus>=0:devel/p5-App-cpanminus \
			p5-DBD-SQLite>=0:databases/p5-DBD-SQLite \
			p5-File-pushd>=0:devel/p5-File-pushd \
			p5-File-Which>=0:sysutils/p5-File-Which \
			p5-Furl>=0:www/p5-Furl \
			p5-Module-Find>=0:devel/p5-Module-Find \
			p5-Module-Functions>=0:devel/p5-Module-Functions \
			p5-Plack-Middleware-ReverseProxy>=0:www/p5-Plack-Middleware-ReverseProxy \
			p5-Protocol-WebSocket>=0:www/p5-Protocol-WebSocket \
			p5-Router-Simple>=0:www/p5-Router-Simple \
			p5-Starlet>=0:www/p5-Starlet \
			p5-Teng>=0:databases/p5-Teng \
			p5-Test-Requires>=0.06:devel/p5-Test-Requires \
			p5-Test-TCP>=0:devel/p5-Test-TCP \
			p5-Test-WWW-Mechanize-PSGI>=0:devel/p5-Test-WWW-Mechanize-PSGI \
			p5-Text-MicroTemplate-Extended>=0:textproc/p5-Text-MicroTemplate-Extended \
			p5-Tiffany>=0:textproc/p5-Tiffany \
			p5-Twiggy>=0:www/p5-Twiggy \
			sqlite3>=0:databases/sqlite3 \
			tree>=0:sysutils/tree

USES=		cpe perl5
CPE_VENDOR=	tokuhirom
CPE_TARGET_SW=	perl
USE_PERL5=	modbuildtiny

NO_ARCH=	yes

.include <bsd.port.mk>
