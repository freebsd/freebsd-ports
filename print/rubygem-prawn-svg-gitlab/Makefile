PORTNAME=	prawn-svg
PORTVERSION=	0.40.4
PORTREVISION=	1
CATEGORIES=	print rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	SVG renderer for Prawn PDF library
WWW=		https://github.com/mogest/prawn-svg

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-css_parser>=1.17.1<4:textproc/rubygem-css_parser \
		rubygem-matrix>=0.4.2<0.5:math/rubygem-matrix \
		rubygem-prawn>=0.11.1<3:print/rubygem-prawn \
		rubygem-rexml-gitlab>=3.4.2<4:textproc/rubygem-rexml-gitlab

USES=		gem

NO_ARCH=	yes

.include <bsd.port.mk>
