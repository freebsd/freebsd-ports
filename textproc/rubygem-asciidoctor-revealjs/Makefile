PORTNAME=	asciidoctor-revealjs
DISTVERSION=	6.0.1
CATEGORIES=	textproc rubygems
MASTER_SITES=	RG

MAINTAINER=	pierre-alain+freebsd@toret.fr
COMMENT=	Convert AsciiDoc documents to an HTML5 presentation to be executed by the reveal.js framework
WWW=		https://github.com/asciidoctor/asciidoctor-reveal.js

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.adoc

RUN_DEPENDS=	rubygem-asciidoctor>=2.0<3:textproc/rubygem-asciidoctor

USES=		gem

NO_ARCH=	yes

PLIST_FILES=	bin/asciidoctor-revealjs

.include <bsd.port.mk>
