PORTNAME=	pyotherside
DISTVERSION=	1.6.2
PORTREVISION=	1
CATEGORIES=	devel
PKGNAMESUFFIX=	-qt6

MAINTAINER=	daniel@shafer.cc
COMMENT=	Asynchronous Python 3 Bindings for Qt 5 and Qt 6
WWW=		https://thp.io/2011/pyotherside/

LICENSE=	ISCL
LICENSE_FILE=	${WRKSRC}/LICENSE

FLAVORS=	qt6 qt5
FLAVOR?=	${FLAVORS:[1]}

.if ${FLAVOR} == qt5
DEPRECATED=		Depends on unsupported Qt 5
EXPIRATION_DATE=	2027-04-01
.endif

USES=		compiler:c++11-lang gettext-runtime gl python qmake
USE_GITHUB=	yes
GH_ACCOUNT=	thp

QMAKE_ARGS=	PYTHON_CONFIG=${PYTHON_CMD}-config

TEST_ENV=	QT_QPA_PLATFORM=offscreen

do-test:
	@(cd ${WRKSRC}/tests && ${SETENV} ${TEST_ENV} ./tests)

.if ${FLAVOR} == qt5
PKGNAMESUFFIX=	-qt5
USES+=		qt:5
USE_GL=		gl
USE_QT=		core declarative declarative-test gui network opengl \
		quickcontrols svg testlib widgets buildtools:build
.else
USES+=		qt:6
USE_GL=		gl opengl
USE_QT=		base declarative svg
.endif

.include <bsd.port.mk>
