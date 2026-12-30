PORTNAME=	UEFITool
DISTVERSIONPREFIX=	v
DISTVERSION=	0.42.0
PORTEPOCH=	1
CATEGORIES=	sysutils

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	UEFI firmware image viewer and editor
WWW=		https://github.com/LongSoft/UEFITool

LICENSE=	BSD0CLAUSE BSD2CLAUSE BSD3CLAUSE MIT MPL20 PD ZLIB
LICENSE_COMB=	multi
LICENSE_FILE_BSD2CLAUSE=	${WRKSRC}/LICENSE.md

USES=		cmake compiler:c++11-lang
USE_GITHUB=	yes

GH_ACCOUNT=	LongSoft

TEST_WRKSRC=	${WRKDIR}/.test

SUB_FILES=	pkg-message

PORTDATA=	guids.csv leakedkeys.pem

OPTIONS_DEFINE=		GUI
OPTIONS_DEFAULT=	GUI
OPTIONS_SUB=		yes

GUI_USES=	gl qt:6
GUI_USE=	GL=opengl QT=base

post-patch-GUI-off:
	${REINPLACE_CMD} -e '/ADD_SUBDIRECTORY(UEFITool)/d' ${WRKSRC}/CMakeLists.txt

post-install:
	${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/common/guids.csv ${WRKSRC}/common/leakedkeys.pem \
		${STAGEDIR}${DATADIR}

do-test:
	${MKDIR} ${TEST_WRKSRC}
	cd ${TEST_WRKSRC} && \
		${SETENVI} ${WRK_ENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} ${WRKSRC}/tests && \
		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} ${_MAKE_JOBS} ${MAKE_ARGS} uefitool_unit_tests && \
		./uefitool_unit_tests

.include <bsd.port.mk>
