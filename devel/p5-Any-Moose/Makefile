PORTNAME=	Any-Moose
PORTVERSION=	0.27
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:ETHER
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for/to use Moose or Mouse modules
WWW=		https://metacpan.org/release/Any-Moose

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

DEPRECATED=	Use devel/p5-Moo instead

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	YES

OPTIONS_DEFINE=		MOOSE MOUSE
OPTIONS_DEFAULT=	MOUSE
MOOSE_DESC=		Use Moose
MOUSE_DESC=		Use Mouse

MOOSE_BUILD_RUN_DEPENDS=	p5-Moose>0:devel/p5-Moose
MOUSE_BUILD_RUN_DEPENDS=	p5-Mouse>=0.40:devel/p5-Mouse

.include <bsd.port.mk>
