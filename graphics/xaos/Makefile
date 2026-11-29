PORTNAME=	xaos
DISTVERSIONPREFIX=	release-
DISTVERSION=	4.3.8
CATEGORIES=	graphics math

MAINTAINER=	joerg.preiss@slesa.de
COMMENT=	Real-time interactive fractal browser
WWW=		https://xaos-project.github.io/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c++17-lang gl qmake qt:6

USE_GITHUB=	yes
GH_ACCOUNT=	xaos-project
GH_PROJECT=	XaoS

USE_GL=		gl
USE_QT=		base tools:build

QMAKE_ARGS+=	INCLUDEPATH+=${LOCALBASE}/include \
		LIBS+=-L${LOCALBASE}/lib

# Project's "make install" ignores the port options and uses a different layout.
# All installation happens in the post-install rules below.
NO_INSTALL=	yes

OPTIONS_DEFINE=		EXAMPLES NLS TUTORIAL
OPTIONS_DEFAULT=	TUTORIAL
OPTIONS_SUB=		yes

TUTORIAL_DESC=	Tutorial fractal sequences

post-install:
	# HACK: original "install" target missing
	${INSTALL_PROGRAM} ${WRKSRC}/bin/xaos ${STAGEDIR}${PREFIX}/bin/xaos
	${INSTALL_DATA} ${WRKSRC}/src/ui/images/xaosbig.png \
		${STAGEDIR}${PREFIX}/share/pixmaps/xaos.png
	${INSTALL_MAN} ${WRKSRC}/doc/xaos.6 \
		${STAGEDIR}${PREFIX}/share/man/man6/xaos.6
	${INSTALL_DATA} ${WRKSRC}/xdg/io.github.xaos_project.XaoS.desktop \
		${STAGEDIR}${PREFIX}/share/applications/io.github.xaos_project.XaoS.desktop

post-install-EXAMPLES-on:
	(cd ${WRKSRC}/examples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR})

post-install-NLS-on:
	# catalogs
	(cd ${WRKSRC}/catalogs && \
		${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/XaoS/catalogs)
	# translation files
	(cd ${WRKSRC}/i18n && ${COPYTREE_SHARE} \
		"*.qm" ${STAGEDIR}${PREFIX}/share/XaoS/i18n)

post-install-TUTORIAL-on:
	(cd ${WRKSRC}/tutorial && \
		${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/XaoS/tutorial)

.include <bsd.port.mk>
