PORTNAME=	net-ssh
PORTVERSION=	7.3.10
CATEGORIES=	security rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	7

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Non-interactive SSH processing
WWW=		https://github.com/net-ssh/net-ssh

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-logger>=0:devel/rubygem-logger

USES=		cpe gem shebangfix
CPE_TARGET_SW=	ruby

NO_ARCH=	yes

PORTSCOUT=	limit:^7\.

SHEBANG_FILES=	support/ssh_tunnel_bug.rb

OPTIONS_DEFINE=	PROMPT_PASSPHRASES
OPTIONS_DEFAULT=PROMPT_PASSPHRASES
PROMPT_PASSPHRASES_DESC=	Prompt for passphrases on keys

PROMPT_PASSPHRASES_RUN_DEPENDS=	rubygem-ruby-termios>=0:comms/rubygem-ruby-termios

.include <bsd.port.mk>
