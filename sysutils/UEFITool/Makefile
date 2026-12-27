PORTNAME=	UEFITool
DISTVERSION=	0.40.0
PORTEPOCH=	1
CATEGORIES=	sysutils

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	UEFI images parser
WWW=		https://github.com/LongSoft/UEFITool

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE.md

USES=		cmake compiler:c++11-lang
USE_GITHUB=	yes

GH_ACCOUNT=	LongSoft

TEST_WRKSRC=	${WRKDIR}/.test

OPTIONS_DEFINE=		GUI
OPTIONS_DEFAULT=	GUI
OPTIONS_SUB=		yes

GUI_USES=	gl qt:6
GUI_USE=	GL=opengl QT=base

post-patch-GUI-off:
	${REINPLACE_CMD} -e '/ADD_SUBDIRECTORY(UEFITool)/d' ${WRKSRC}/CMakeLists.txt

do-test:
	${MKDIR} ${TEST_WRKSRC}
	cd ${TEST_WRKSRC} && \
		${SETENVI} ${WRK_ENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} ${WRKSRC}/tests && \
		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} ${_MAKE_JOBS} ${MAKE_ARGS} uefitool_unit_tests && \
		./uefitool_unit_tests

.include <bsd.port.mk>
