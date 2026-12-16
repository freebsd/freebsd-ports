PORTNAME=	nvidia-drm-latest-kmod
PORTREVISION=	1
CATEGORIES=	graphics

RUN_DEPENDS+=	drm-latest-kmod>=0:graphics/drm-latest-kmod
CONFLICTS_INSTALL=	nvidia-drm-515-kmod* nvidia-drm-61-kmod* nvidia-drm-66-kmod* nvidia-drm-612-kmod*

.include "${.CURDIR}/../drm-latest-kmod/Makefile.version"
.include "${.CURDIR}/../nvidia-drm-kmod/Makefile.common"

.include <bsd.port.options.mk>

.if ${OPSYS} == FreeBSD && ${OSVERSION} < 1600018
IGNORE=		only for FreeBSD 16-CURRENT 1600018 and above, use nvidia-drm-612-kmod on FreeBSD 15
.endif

.include <bsd.port.mk>
