PORTNAME=	net-imap
PORTVERSION=	0.6.4.1
CATEGORIES=	mail rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Ruby client api for Internet Message Access Protocol
WWW=		https://github.com/ruby/net-imap

LICENSE=	BSD-2-Clause Ruby
LICENSE_COMB=	dual
LICENSE_FILE_BSD2CLAUSE=${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-date>=0:devel/rubygem-date \
		rubygem-net-protocol>=0:net/rubygem-net-protocol

USES=		cpe gem

CPE_VENDOR=	ruby-lang
CPE_PRODUCT=	net::imap

NO_ARCH=	yes

.include <bsd.port.mk>
