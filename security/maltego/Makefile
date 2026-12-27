PORTNAME=	maltego
DISTVERSION=	4.15.0
CATEGORIES=	security java
MASTER_SITES=	https://downloads.maltego.com/maltego-v4/linux/
DISTNAME=	Maltego.v${DISTVERSION}.linux

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Graphical link analysis tool for open source intelligence
WWW=		https://www.maltego.com/

LICENSE=	MALTEGO
LICENSE_NAME=	Maltego General License Terms
LICENSE_TEXT=	See https://www.maltego.com/license-agreement/
LICENSE_PERMS=	no-dist-mirror no-dist-sell no-pkg-mirror no-pkg-sell \
		auto-accept

ONLY_FOR_ARCHS=	amd64

RUN_DEPENDS=	libsecret>0:security/libsecret

USES=		cpe java:run zip
JAVA_VERSION=	17 21

DESKTOP_ENTRIES=	"Maltego" \
			"Link analysis and data mining" \
			"${DATADIR}/bin/maltego.ico" \
			"maltego" \
			"Network;Security;" \
			false

NO_BUILD=	yes
SUB_FILES=	maltego
SUB_LIST=	JAVA_HOME=${JAVA_HOME}

WRKSRC=		${WRKDIR}/${PORTNAME}_${DISTVERSION}

do-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}${DATADIR}
	${INSTALL_SCRIPT} ${WRKSRC}/bin/maltego ${STAGEDIR}${DATADIR}/bin
	${INSTALL_SCRIPT} ${WRKDIR}/maltego ${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
