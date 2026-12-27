PORTNAME=	burpsuite
DISTVERSION=	2026.12.4
CATEGORIES=	security java
MASTER_SITES=	https://portswigger.net/burp/releases/download?product=desktop&version=${DISTVERSION}&type=Jar&dummy=/
DISTNAME=	burpsuite_desktop_v${DISTVERSION}
EXTRACT_SUFX=	.jar

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Toolkit for testing the security of web applications
WWW=		https://portswigger.net/burp

LICENSE=	PORTSWIGGER
LICENSE_NAME=	PortSwigger End User Licence Agreement
LICENSE_FILE=	${WRKSRC}/resources/Legal/Eula.txt
LICENSE_PERMS=	no-dist-mirror no-dist-sell no-pkg-mirror no-pkg-sell auto-accept

USES=		cpe java:run
CPE_VENDOR=	portswigger
CPE_PRODUCT=	burp_suite
JAVA_VERSION=	21+

DESKTOP_ENTRIES=	"Burp Suite" \
			"Web application security testing" \
			"burpsuite" \
			"burpsuite" \
			"System;Security;" \
			false

NO_BUILD=	yes
SUB_FILES=	burpsuite
SUB_LIST=	JAVA=${JAVA}
NO_WRKSUBDIR=	yes

PLIST_FILES=	bin/burpsuite \
		${JAVAJARDIR}/burpsuite.jar \
		share/pixmaps/burpsuite.png

OPTIONS_DEFINE_amd64=	BROWSER

BROWSER_DESC=	Linux libraries for the bundled browser

BROWSER_USES=	linux:rl9
BROWSER_USE=	LINUX=alsalib,at-spi2-atk,at-spi2-core,atk,cairo,cups-libs \
		LINUX=dbuslibs,dri,expat,libxkbcommon,nspr,nss,pango \
		LINUX=systemd-libs,xorglibs
BROWSER_VARS_OFF=	NO_ARCH=yes

do-extract:
	@${MKDIR} ${WRKSRC}
	${TAR} -xf ${DISTDIR}/${DISTNAME}${EXTRACT_SUFX} -C ${WRKSRC} \
		resources/Legal/Eula.txt resources/Media/icon64community.png

do-install:
	@${MKDIR} ${STAGEDIR}${JAVAJARDIR}
	${INSTALL_DATA} ${DISTDIR}/${DISTNAME}${EXTRACT_SUFX} \
		${STAGEDIR}${JAVAJARDIR}/burpsuite.jar
	${INSTALL_SCRIPT} ${WRKDIR}/burpsuite ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/resources/Media/icon64community.png \
		${STAGEDIR}${PREFIX}/share/pixmaps/burpsuite.png

.include <bsd.port.mk>
