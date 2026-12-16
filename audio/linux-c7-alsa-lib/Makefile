PORTNAME=	alsa-lib
PORTVERSION=	1.1.8
DISTVERSIONSUFFIX=	-1.el7
CATEGORIES=	audio linux

MAINTAINER=	emulation@FreeBSD.org
COMMENT=	Advanced Linux Sound Architecture libraries (Linux CentOS ${LINUX_DIST_VER})
WWW=		https://www.alsa-project.org/

LICENSE=	GPLv3

RUN_DEPENDS=	alsa-lib>0:audio/alsa-lib

USES=		cpe linux:c7
USE_LDCONFIG=	yes
USE_LINUX_RPM=	yes
CPE_VENDOR=	alsa-project
CPE_TARGET_SW=	linux

CONFLICTS=	linux-c6-${PORTNAME}

OPTIONS_DEFINE=	DOCS

post-patch:
	@${RM} -r ${WRKSRC}/etc/* ${WRKSRC}/lib/modprobe.d \
		${WRKSRC}/usr/share/doc/alsa-lib

post-install:
	${LN} -sf ${LOCALBASE}/etc/asound.conf ${STAGEDIR}${PREFIX}/etc

.include <bsd.port.mk>
