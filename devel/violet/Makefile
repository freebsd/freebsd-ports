PORTNAME=	violet
DISTVERSION=	2.7.0
CATEGORIES=	devel editors java
MASTER_SITES=	SF/${PORTNAME}/violetumleditor/${DISTVERSION}-SNAPSHOT/
DISTNAME=	violetumleditor-${DISTVERSION}-SNAPSHOT
EXTRACT_SUFX=	.jar
EXTRACT_ONLY=

MAINTAINER=	alven@FreeBSD.org
COMMENT=	Easy to learn and use UML editor
WWW=		https://horstmann.com/violet/ \
		https://sourceforge.net/projects/violet/

LICENSE=	GPLv2

USES=		java

DATADIR=	${JAVASHAREDIR}/${PORTNAME}

NO_ARCH=	yes
NO_BUILD=	yes
SUB_FILES=	${PORTNAME}

PLIST_FILES=	bin/violet ${DATADIR}/violet.jar

do-install:
	${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_SCRIPT} ${WRKDIR}/${PORTNAME} ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${DISTDIR}/${DISTFILES} ${STAGEDIR}${DATADIR}/${PORTNAME}.jar

.include <bsd.port.mk>
