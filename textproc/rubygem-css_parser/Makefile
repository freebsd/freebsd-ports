PORTNAME=	css_parser
PORTVERSION=	3.6.0
PORTREVISION=	1
CATEGORIES=	textproc www rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Set of classes for parsing CSS in Ruby
WWW=		https://github.com/premailer/css_parser

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-addressable>=0:www/rubygem-addressable \
		rubygem-base64>=0:converters/rubygem-base64 \
		rubygem-ssrf_filter>=1.5<2:security/rubygem-ssrf_filter

USES=		cpe gem

CPE_VENDOR=	premailer

NO_ARCH=	yes

.include <bsd.port.mk>
