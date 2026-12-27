PORTNAME=	dtv-scan-tables
DISTVERSION=	2026-03-16
DISTVERSIONSUFFIX=	-7a595d06a6b0
PORTEPOCH=	1
CATEGORIES=	multimedia
MASTER_SITES=	https://linuxtv.org/downloads/dtv-scan-tables/

MAINTAINER=	decke@FreeBSD.org
COMMENT=	Digital TV scan tables from linuxtv.org
WWW=		https://linuxtv.org/

LICENSE=	GPL-2.0-only LGPL-2.1-only
LICENSE_COMB=	multi
LICENSE_FILE_GPL-2.0-only=	${WRKSRC}/COPYING
LICENSE_FILE_LGPL-2.1-only=	${WRKSRC}/COPYING.LGPL

USES=		tar:bz2

NO_ARCH=	yes
NO_BUILD=	yes

WRKSRC=		${WRKDIR}/usr/share/dvb

do-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	@(cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}${DATADIR} "-not -name COPYING\*")

.include <bsd.port.mk>
