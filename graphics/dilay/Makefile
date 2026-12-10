PORTNAME=	dilay
DISTVERSION=	1.9.0
PORTREVISION=	7
CATEGORIES=	graphics

PATCH_SITES=	https://github.com/${GH_ACCOUNT}/${GH_PROJECT}/commit/
PATCHFILES=	69d6cc607e1b01cc3da7aedb3263f0f59f81114b.patch:-p1 # Qt6 support: https://github.com/abau/dilay/pull/64

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	3D sculpting application
WWW=		https://abau.org/dilay/ \
		https://github.com/abau/dilay

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${LOCALBASE}/include/glm/glm.hpp:math/glm

USES=		compiler:c++17-lang gl gmake qmake qt:6
USE_CXXSTD=	c++17
USE_GL=		gl
USE_QT=		base tools:build

USE_GITHUB=	yes
GH_ACCOUNT=	abau

MAKE_JOBS_UNSAFE=	yes  # Workaround for: https://github.com/abau/dilay/issues/19 parallel build fails (still a problem despite having been closed)

do-test:
	@cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ./run-tests

PLIST_FILES=	bin/dilay \
		share/applications/dilay.desktop
.for sz in 16 32 48 256
PLIST_FILES+=	share/icons/hicolor/${sz}x${sz}/apps/dilay.png
.endfor

# tests as of 1.9.0: all tests ran successfully

.include <bsd.port.mk>
