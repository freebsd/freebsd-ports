PORTNAME=	drawio
PORTVERSION=	32.8.0
DISTVERSIONPREFIX=	amd64-
PORTREVISION=	1
CATEGORIES=	graphics
MASTER_SITES=	https://github.com/jgraph/drawio-desktop/releases/download/v${PORTVERSION}/
EXTRACT_SUFX=	.deb

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Diagramming and whiteboarding desktop app
WWW=		https://drawio.com/

LICENSE=	APACHE20

USES=		cpe desktop-file-utils electronfix:44 shared-mime-info
CPE_VENDOR=	diagrams

NO_BUILD=	yes
SUB_FILES=	drawio
NO_WRKSUBDIR=	yes

ELECTRONFIX_MAIN_EXECUTABLE=	drawio

post-extract:
	cd ${WRKSRC} && ${TAR} -xvf data.tar.xz

do-install:
	cd ${WRKSRC}/opt/ && ${COPYTREE_SHARE} ${PORTNAME} ${STAGEDIR}${PREFIX}/share
	cd ${WRKSRC}/usr/share && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share
	${INSTALL_SCRIPT} ${WRKDIR}/${PORTNAME} ${STAGEDIR}${PREFIX}/bin
	${FIND} ${STAGEDIR}${PREFIX} -name '*.orig' -delete

.include <bsd.port.mk>
