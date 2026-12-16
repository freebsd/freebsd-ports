PORTNAME=	cyberchef
DISTVERSION=	11.7.0
CATEGORIES=	security
MASTER_SITES=	https://github.com/gchq/CyberChef/releases/download/v${DISTVERSION}/
DISTNAME=	CyberChef_2380912b8dc8bff57db7bee5826f03ce1ea9cbba

MAINTAINER=	dvl@FreeBSD.org
COMMENT=	Cyber operations within a web browser
WWW=		https://github.com/gchq/CyberChef/

LICENSE=	APACHE20

USES=		cpe zip
CPE_VENDOR=	gchq

NO_BUILD=	yes
NO_ARCH=	yes
NO_WRKSUBDIR=	yes

do-install:
	${MKDIR} ${STAGEDIR}${WWWDIR}
	${INSTALL_DATA} ${WRKSRC}/CyberChef_v${DISTVERSION}.html \
		${STAGEDIR}${WWWDIR}/index.html
	cd ${WRKSRC} && ${COPYTREE_SHARE} "images modules assets" \
		${STAGEDIR}${WWWDIR}/

.include <bsd.port.mk>
