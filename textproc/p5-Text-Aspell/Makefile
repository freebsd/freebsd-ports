PORTNAME=	Text-Aspell
PORTVERSION=	0.09
PORTREVISION=	3
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl interface to the GNU Aspell library
WWW=		https://metacpan.org/release/Text-Aspell

LIB_DEPENDS=	libaspell.so:textproc/aspell

USES=			perl5
USE_PERL5=		configure
CONFIGURE_ARGS+=	"LIBS=-L${LOCALBASE}/lib -laspell" \
			INC=-I${LOCALBASE}/include

.include <bsd.port.mk>
