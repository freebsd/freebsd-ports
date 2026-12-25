PORTNAME=	HTML-FormatExternal
PORTVERSION=	26
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	HTML to text formatting using external programs
WWW=		https://metacpan.org/release/HTML-FormatExternal

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_RUN_DEPENDS=	p5-constant-defer>=0:devel/p5-constant-defer \
			p5-IPC-Run>0:devel/p5-IPC-Run \
			p5-URI>=0.08:net/p5-URI

OPTIONS_DEFINE=		ELINKS HTML2TEXT LINKS LYNX LYNX_CURRENT NETRIK W3M
OPTIONS_DEFAULT=	LYNX

INSTALL_TARGET=	pure_install
NO_ARCH=	yes
USES=		perl5
USE_PERL5=	configure

ELINKS_DESC=			Install with elinks
ELINKS_BUILD_RUN_DEPENDS=	elinks:www/elinks
HTML2TEXT_DESC=			Install with html2text
HTML2TEXT_BUILD_RUN_DEPENDS=	html2text:textproc/html2text
LINKS_DESC=			Install with links
LINKS_BUILD_RUN_DEPENDS=	links:www/links
LYNX_DESC=			Install with lynx
LYNX_BUILD_RUN_DEPENDS=		lynx:www/lynx
LYNX_CURRENT_DESC=		Install with lynx-current
LYNX_CURRENT_BUILD_RUN_DEPENDS=	lynx:www/lynx-current
NETRIK_DESC=			Install with netrik
NETRIK_BUILD_RUN_DEPENDS=	netrik:www/netrik
W3M_DESC=			Install with w3m
W3M_BUILD_RUN_DEPENDS=		w3m:www/w3m

.include <bsd.port.mk>
