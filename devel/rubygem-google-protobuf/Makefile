PORTNAME=	google-protobuf
PORTVERSION=	4.37.0
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Ruby extension to Google Protocol Buffers
WWW=		https://protobuf.dev/ \
		https://github.com/protocolbuffers/protobuf \
		https://github.com/protocolbuffers/protobuf/tree/main/ruby

LICENSE=	BSD3CLAUSE

RUN_DEPENDS=	rubygem-rake>=13.3<14:devel/rubygem-rake

USES=		cpe gem shebangfix

CPE_VENDOR=	google
CPE_PRODUCT=	protobuf

SHEBANG_GLOB=	*.rb

.include <bsd.port.mk>
