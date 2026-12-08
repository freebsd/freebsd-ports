PORTNAME=	concurrent-ruby-ext
PORTVERSION=	1.3.8
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	C extensions to optimize the concurrent-ruby
WWW=		https://github.com/ruby-concurrency/concurrent-ruby

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-concurrent-ruby>=${PORTVERSION}<${PORTVERSION}_99:devel/rubygem-concurrent-ruby

USES=		cpe gem
CPE_VENDOR=	rubyconcurrency
CPE_PRODUCT=	concurrent_ruby
CPE_TARGET_SW=	ruby

.include <bsd.port.mk>
