PORTNAME=	rbs
PORTVERSION=	4.2.0
CATEGORIES=	devel rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Language for type signatures for Ruby and standard library definitions
WWW=		https://github.com/ruby/rbs

LICENSE=	BSD-2-Clause Ruby
LICENSE_COMB=	dual
LICENSE_FILE_BSD-2-Clause=${WRKSRC}/BSDL
LICENSE_FILE_Ruby=	${WRKSRC}/COPYING

RUN_DEPENDS=	rubygem-logger-gitlab>=0:devel/rubygem-logger-gitlab \
		rubygem-prism>=1.6.0:textproc/rubygem-prism \
		rubygem-tsort>=0:devel/rubygem-tsort

USES=		gem

PLIST_FILES=	bin/rbs

.include <bsd.port.mk>
