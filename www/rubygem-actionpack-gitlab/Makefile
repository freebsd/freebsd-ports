PORTNAME=	actionpack
PORTVERSION=	${RAILS_VERSION}
CATEGORIES=	www rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Action Controller and Action View of Rails MVC Framework
WWW=		https://github.com/rails/rails/tree/main/actionpack \
		https://rubyonrails.org/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-actionview-gitlab>=${PORTVERSION}<${PORTVERSION}_99:devel/rubygem-actionview-gitlab \
		rubygem-activesupport-gitlab>=${PORTVERSION}<${PORTVERSION}_99:devel/rubygem-activesupport-gitlab \
		rubygem-nokogiri>=1.8.5:textproc/rubygem-nokogiri \
		rubygem-rack-gitlab>=2.2.4:www/rubygem-rack-gitlab \
		rubygem-rack-session-gitlab>=1.0.1:www/rubygem-rack-session-gitlab \
		rubygem-rack-test-gitlab>=0.6.3:www/rubygem-rack-test-gitlab \
		rubygem-rails-dom-testing-rails-gitlab>=2.2<3:textproc/rubygem-rails-dom-testing-rails-gitlab \
		rubygem-rails-html-sanitizer-gitlab>=1.6<2:textproc/rubygem-rails-html-sanitizer-gitlab \
		rubygem-useragent>=0.16<1:devel/rubygem-useragent

USES=		cpe gem
CPE_VENDOR=	actionpack_project
CPE_TARGET_SW=	ruby

NO_ARCH=	yes

.include "${.CURDIR}/../../www/gitlab/Makefile.common"
.include <bsd.port.mk>
