PORTNAME=	nvidia-drm-61-kmod
PORTREVISION=	1
CATEGORIES=	graphics

RUN_DEPENDS+=	drm-61-kmod>=0:graphics/drm-61-kmod
CONFLICTS_INSTALL=	nvidia-drm-515-kmod* nvidia-drm-66-kmod* nvidia-drm-612-kmod* nvidia-drm-latest-kmod*

.include "${.CURDIR}/../drm-61-kmod/Makefile.version"
.include "${.CURDIR}/../nvidia-drm-kmod/Makefile.common"

.include <bsd.port.options.mk>

.if ${OPSYS} == FreeBSD && ${OSVERSION} >= 1500000
IGNORE=		only for FreeBSD 14, use nvidia-drm-66-kmod or nvidia-drm-612-kmod on FreeBSD 15 and later
.endif

.include <bsd.port.mk>
