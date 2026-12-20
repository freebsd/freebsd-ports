PORTNAME=	clthreads
DISTVERSION=	2.4.4
CATEGORIES=	devel
MASTER_SITES=	https://kokkinizita.linuxaudio.org/linuxaudio/downloads/

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	C++ wrapper library around the POSIX threads API
WWW=		https://kokkinizita.linuxaudio.org/linuxaudio

LICENSE=	LGPL21
LICENSE_FILE=	${WRKSRC}/../COPYING

USES=		tar:xz
USE_LDCONFIG=	yes

WRKSRC=		${WRKDIR}/${PORTNAME}
WRKSRC_SUBDIR=	source

ALL_TARGET=

PLIST_FILES=	include/clthreads.h \
		lib/libclthreads.so \
		lib/libclthreads.so.${DISTVERSION:R:R} \
		lib/libclthreads.so.${DISTVERSION}

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libclthreads.so.${DISTVERSION}

.include <bsd.port.mk>
