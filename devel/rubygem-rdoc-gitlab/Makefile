PORTNAME=	rdoc
PORTVERSION=	8.1.0
PORTREVISION=	1
CATEGORIES=	devel rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	RDoc produces HTML and command-line documentation for Ruby projects
WWW=		https://ruby.github.io/rdoc/ \
		https://github.com/ruby/rdoc

LICENSE=	GPL-2.0-only Ruby
LICENSE_COMB=	dual
LICENSE_FILE_Ruby=	${WRKSRC}/LICENSE.rdoc

RUN_DEPENDS=	rubygem-erb-gitlab>=0:devel/rubygem-erb-gitlab \
		rubygem-prism>=1.6.0:textproc/rubygem-prism \
		rubygem-rbs-gitlab>=4.0.0:devel/rubygem-rbs-gitlab \
		rubygem-tsort>=0:devel/rubygem-tsort

USES=		cpe gem

NO_ARCH=	yes

PLIST_FILES=	bin/rdoc \
		bin/ri \
		share/man/man1/ri.1.gz

CPE_VENDOR=	ruby-lang

post-install:
	${INSTALL_DATA} ${WRKSRC}/man/ri.1 ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
