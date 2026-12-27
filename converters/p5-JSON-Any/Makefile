PORTNAME=	JSON-Any
PORTVERSION=	1.40
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl Wrapper Class for the various JSON classes
WWW=		https://metacpan.org/release/JSON-Any

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

TEST_DEPENDS=	p5-Cpanel-JSON-XS>=0:converters/p5-Cpanel-JSON-XS \
		p5-JSON-DWIW>=0:converters/p5-JSON-DWIW \
		p5-JSON-XS>=0:converters/p5-JSON-XS \
		p5-JSON>=0:converters/p5-JSON \
		p5-Test-Fatal>=0:devel/p5-Test-Fatal \
		p5-Test-Needs>=0:devel/p5-Test-Needs \
		p5-Test-Warnings>=0.009:devel/p5-Test-Warnings \
		p5-Test-Without-Module>=0.17:devel/p5-Test-Without-Module

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

# Author preference: Cpanel::JSON::XS > JSON::XS > JSON::PP > JSON > JSON::DWIW
OPTIONS_DEFINE=		CPANEL JSON JSON_DWIW JSON_PP JSON_XS
OPTIONS_DEFAULT=	CPANEL
CPANEL_DESC=		Use Cpanel::JSON::XS
JSON_DESC=		Use JSON
JSON_DWIW_DESC=		Use JSON::DWIW
JSON_PP_DESC=		Use JSON::PP
JSON_XS_DESC=		Use JSON::XS

CPANEL_BUILD_RUN_DEPENDS=	p5-Cpanel-JSON-XS>=0:converters/p5-Cpanel-JSON-XS
JSON_BUILD_RUN_DEPENDS=		p5-JSON>=0:converters/p5-JSON
JSON_DWIW_BUILD_RUN_DEPENDS=	p5-JSON-DWIW>=0:converters/p5-JSON-DWIW
JSON_XS_BUILD_RUN_DEPENDS=	p5-JSON-XS>=0:converters/p5-JSON-XS

.include <bsd.port.mk>
