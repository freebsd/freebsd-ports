PORTNAME=	beadm
DISTVERSION=	1.3.6
CATEGORIES=	sysutils

MAINTAINER=	vermaden@interia.pl
COMMENT=	Solaris like utility to manage ZFS Boot Environments on FreeBSD
WWW=		https://github.com/vermaden/beadm/

LICENSE=	BSD-2-Clause

USE_GITHUB=	yes
GH_ACCOUNT=	vermaden

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	sbin/${PORTNAME} \
		share/man/man8/${PORTNAME}.8.gz

do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/${PORTNAME} \
		${STAGEDIR}${PREFIX}/sbin/${PORTNAME}
	${INSTALL_MAN} ${WRKSRC}/${PORTNAME}.8 \
		${STAGEDIR}${PREFIX}/share/man/man8/

.include <bsd.port.mk>
