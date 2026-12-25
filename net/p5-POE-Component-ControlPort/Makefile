PORTNAME=	POE-Component-ControlPort
DISTVERSION=	0.01
PORTREVISION=	2
CATEGORIES=	net perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SUNGO
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Network control port for POE applications
WWW=		https://metacpan.org/release/SUNGO/POE-Component-ControlPort-0.01

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Authen-Libwrap>=0:security/p5-Authen-Libwrap \
			p5-Params-Validate>=0:devel/p5-Params-Validate \
			p5-POE>=0:devel/p5-POE

USES=		perl5
USE_PERL5=	configure

post-patch:
	@${REINPLACE_CMD} -e 's|\(my $$ret = \).*|\1 0;|' ${WRKSRC}/Makefile.PL

.include <bsd.port.mk>
