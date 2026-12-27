PORTNAME=	gitlab-mail_room
PORTVERSION=	1.2.1
CATEGORIES=	mail rubygems
MASTER_SITES=	RG

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Proxy email (gmail) from IMAP to a delivery method
WWW=		https://gitlab.com/gitlab-org/ruby/gems/gitlab-mail_room

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-az-identity>=0.2<1:security/rubygem-az-identity \
		rubygem-jwt>=2.0<4:www/rubygem-jwt \
		rubygem-net-imap-gitlab>=0.5<0.7:mail/rubygem-net-imap-gitlab \
		rubygem-oauth2-gitlab>=2.0.9<3:net/rubygem-oauth2-gitlab \
		rubygem-redis-gitlab>=5<6:databases/rubygem-redis-gitlab \
		rubygem-redis-cloud-auth>=0.2<1:databases/rubygem-redis-cloud-auth \
		rubygem-redis-namespace-gitlab>=1.8.2<2:databases/rubygem-redis-namespace-gitlab

USES=		gem

NO_ARCH=	yes

PLIST_FILES=	bin/mail_room

.include <bsd.port.mk>
