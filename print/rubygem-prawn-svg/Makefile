PORTNAME=	prawn-svg
PORTVERSION=	1.1.0
PORTREVISION=	1
CATEGORIES=	print rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	SVG renderer for Prawn PDF library
WWW=		https://github.com/mogest/prawn-svg

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-addressable>=2.10.0<3:www/rubygem-addressable \
		rubygem-css_parser>=1.17.1<4:textproc/rubygem-css_parser \
		rubygem-matrix>=0.4.2<0.5:math/rubygem-matrix \
		rubygem-prawn>=2.3.0<3:print/rubygem-prawn \
		rubygem-rexml>=3.4.2<4:textproc/rubygem-rexml \
		rubygem-ssrf_filter>=1.6<2:security/rubygem-ssrf_filter

USES=		gem

NO_ARCH=	yes

.include <bsd.port.mk>
