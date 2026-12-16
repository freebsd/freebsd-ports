PORTNAME=	linklint
DISTVERSION=	2.3.6.d
PORTREVISION=	1
CATEGORIES=	www
MASTER_SITES=	http://www.linklint.org/download/ \
		LOCAL/ehaupt

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Perl script that checks links on web sites
WWW=		http://www.linklint.org/

LICENSE=	GPL-2.0-or-later

USES=		shebangfix perl5
USE_PERL5=	run
NO_ARCH=	yes
NO_BUILD=	yes

SHEBANG_FILES=	${DISTNAME}

PLIST_FILES=	bin/linklint

do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/${DISTNAME} \
		${STAGEDIR}${PREFIX}/bin/${PORTNAME}

.include <bsd.port.mk>
