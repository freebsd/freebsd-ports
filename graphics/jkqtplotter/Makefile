PORTNAME=	jkqtplotter
DISTVERSION=	5.0.0 # not tagged yet, see https://github.com/jkriege2/JKQtPlotter/issues/155
PORTREVISION=	1
CATEGORIES=	graphics
PKGNAMESUFFIX=	-qt6

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Extensive Qt plotter framework
WWW=		https://github.com/jkriege2/JKQtPlotter

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake compiler:c++11-lang dos2unix gl qt:6
USE_GL=		opengl
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	jkriege2
GH_PROJECT=	JKQtPlotter
GH_TAGNAME=	ff89c530

DOS2UNIX_FILES=	CMakeLists.txt \
		lib/jkqtmathtext/CMakeLists.txt \
		lib/jkqtplotter/graphs/jkqtpbarchart.h \
		lib/jkqtplotter/graphs/jkqtpcontour.h \
		lib/jkqtplotter/graphs/jkqtpfilledcurve.h \
		lib/jkqtplotter/graphs/jkqtpimpulses.h \
		lib/jkqtplotter/graphs/jkqtprange.h \
		lib/jkqtplotter/graphs/jkqtpscatter.h \
		lib/jkqtplotter/graphs/jkqtpspecialline.h

USE_QT=		base svg tools:build

CMAKE_ON=	JKQtPlotter_BUILD_SHARED_LIBS
CMAKE_OFF=	JKQtPlotter_BUILD_STATIC_LIBS \
		JKQtPlotter_BUILD_TOOLS \
		JKQtPlotter_BUILD_TESTS \
		JKQtPlotter_BUILD_EXAMPLES \
		JKQtPlotter_BUILD_DECORATE_LIBNAMES_WITH_BUILDTYPE

CMAKE_ARGS=	-DCMAKE_INSTALL_INCLUDEDIR=include/qt6

PLIST_SUB=	CMAKE_BUILD_TYPE=release \
		QT_VER=6

OPTIONS_DEFINE=	EXAMPLES

EXAMPLESDIR=	${PREFIX}/share/examples/${PORTNAME}6
PORTEXAMPLES=	*

post-patch:
	@${REINPLACE_CMD} -e 's|NAMES Qt6 Qt5|NAMES Qt6|g' \
		${WRKSRC}/cmake/jkqtplotter_common_qtsettings.cmake

post-install-EXAMPLES-on:
	@cd ${FILESDIR}/examples && \
		${COPYTREE_SHARE} all-in-tabs ${STAGEDIR}${EXAMPLESDIR} && \
		${COPYTREE_SHARE} simple-plot ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
