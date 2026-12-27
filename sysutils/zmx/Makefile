PORTNAME=	zmx
DISTVERSIONPREFIX=	v
DISTVERSION=	1.0.1
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	br@barrettruth.com
COMMENT=	Session persistence for terminal processes
WWW=		https://zmx.sh

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	bash:shells/bash

USES=		zig

WITHOUT_FBSD10_FIX=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	neurosnap

PLIST_FILES=	bin/zmx

do-test:
	@(cd ${BUILD_WRKSRC} && ${SETENVI} ${WRK_ENV} ${ZIG_ENV} ${ZIG_CMD} build test ${ZIG_ARGS})

.include <bsd.port.mk>
