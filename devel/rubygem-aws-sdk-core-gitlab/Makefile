PORTNAME=	aws-sdk-core
PORTVERSION=	3.269.0
PORTREVISION=	1
CATEGORIES=	devel rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	AWS SDK for Ruby - Core
WWW=		https://github.com/aws/aws-sdk-ruby/tree/version-3/gems/aws-sdk-core

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-aws-eventstream>=1.4.1<2:devel/rubygem-aws-eventstream \
		rubygem-aws-partitions>=1.992.0<2:devel/rubygem-aws-partitions \
		rubygem-aws-sigv4>=1.9<2:devel/rubygem-aws-sigv4 \
		rubygem-base64>=0:converters/rubygem-base64 \
		rubygem-bigdecimal-gitlab>=0:math/rubygem-bigdecimal-gitlab \
		rubygem-jmespath>=1.6.1<2:devel/rubygem-jmespath \
		rubygem-logger-gitlab>=0:devel/rubygem-logger-gitlab \
		rubygem-rexml-gitlab>=3.4.2<4:textproc/rubygem-rexml-gitlab

USES=		gem

NO_ARCH=	yes

.include <bsd.port.mk>
