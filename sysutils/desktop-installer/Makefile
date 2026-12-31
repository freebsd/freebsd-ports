PORTNAME=	desktop-installer
DISTVERSION=	1.4.0
CATEGORIES=	sysutils

MAINTAINER=	jwb@FreeBSD.org
COMMENT=	Quickly configure a DragonFly or FreeBSD desktop system
WWW=		https://github.com/outpaddling/desktop-installer

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	auto-admin>=0.9.0:sysutils/auto-admin

USES=		desktop-file-utils
USE_GITHUB=	yes
GH_ACCOUNT=	outpaddling

NO_BUILD=	yes
NO_ARCH=	yes

do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/`uname`/${PORTNAME} ${STAGEDIR}${PREFIX}/sbin
	${INSTALL_SCRIPT} ${WRKSRC}/Scripts/battery-shutdown.sh ${STAGEDIR}${PREFIX}/sbin
	${INSTALL_MAN} ${WRKSRC}/`uname`/${PORTNAME}.8 \
		${STAGEDIR}${PREFIX}/share/man/man8
	@${MKDIR} ${STAGEDIR}${DATADIR}
	cd ${WRKSRC}/Common && ${COPYTREE_SHARE} . ${STAGEDIR}${DATADIR}
	cd ${WRKSRC}/`uname` && ${COPYTREE_SHARE} XDM ${STAGEDIR}${DATADIR}

.include <bsd.port.mk>
