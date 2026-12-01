PORTNAME=	rubocop-ast
PORTVERSION=	1.53.0
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	RuboCop Node and NodePattern classes
WWW=		https://docs.rubocop.org/rubocop-ast/ \
		https://github.com/rubocop/rubocop-ast

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-ast>=2.4<3:devel/rubygem-ast \
		rubygem-parser>=3.3.7.2:devel/rubygem-parser \
		rubygem-prism>=1.7:textproc/rubygem-prism \
		rubygem-racc>=0:devel/rubygem-racc

USES=		gem

NO_ARCH=	yes

.include <bsd.port.mk>
