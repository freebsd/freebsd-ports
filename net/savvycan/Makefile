PORTNAME=	savvycan
DISTVERSION=	243_2
PORTEPOCH=	2
CATEGORIES=	net

MAINTAINER=	leres@FreeBSD.org
COMMENT=	CAN bus reverse engineering and capture tool
WWW=		https://www.savvycan.com/

LICENSE=	MIT

USES=		compiler:c++17-lang gl gmake pkgconfig qmake qt:6
USE_GL=		opengl
USE_QT=		base declarative serialbus serialport tools

USE_GITHUB=	yes
GH_TUPLE=	collin80:SavvyCAN:V${DISTVERSION}
NO_MTREE=	yes
PLIST_FILES=	bin/savvycan

PORTSCOUT=	skipv:continuous

OPTIONS_DEFINE+=	EXAMPLES

PORTEXAMPLES=	*

.include <bsd.port.options.mk>

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/bin
	${INSTALL_PROGRAM} ${WRKSRC}/SavvyCAN ${STAGEDIR}${PREFIX}/bin/savvycan
.if ${PORT_OPTIONS:MEXAMPLES}
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	cd ${WRKSRC}/examples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}
.endif

.include <bsd.port.mk>
