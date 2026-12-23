PORTNAME=	renderdoc
DISTVERSIONPREFIX=	v
DISTVERSION=	1.47
CATEGORIES=	graphics

MAINTAINER=	git@thecortexmancer.org
COMMENT=	Frame-capture based graphics debugger
WWW=		https://renderdoc.org/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

LIB_DEPENDS=	libxcb-keysyms.so:x11/xcb-util-keysyms

USES=		cmake compiler:c++14-lang iconv:wchar_t localbase pkgconfig xorg
USE_GITHUB=	yes
GH_ACCOUNT=	baldurk
USE_XORG=	x11 xcb
USE_LDCONFIG=	yes

CMAKE_OFF=	ENABLE_PYRENDERDOC
CMAKE_ARGS=	-DVULKAN_LAYER_FOLDER:PATH=${PREFIX}/share/vulkan/implicit_layer.d

OPTIONS_DEFINE=		QRENDERDOC
OPTIONS_DEFAULT=	QRENDERDOC
OPTIONS_SUB=		yes

QRENDERDOC_DESC=	Build Qt 5 GUI (qrenderdoc)
QRENDERDOC_USES=	python qt:5
QRENDERDOC_USE=		QT=core,gui,widgets,network,svg,x11extras,buildtools:build,qmake:build
QRENDERDOC_BUILD_DEPENDS=	autoconf:devel/autoconf \
			automake:devel/automake \
			bison:devel/bison \
			libtool:devel/libtool \
			pcre-config:devel/pcre
QRENDERDOC_CMAKE_BOOL=	ENABLE_QRENDERDOC
QRENDERDOC_DISTFILES=	renderdoc-modified-7.zip
QRENDERDOC_MASTER_SITES=	https://github.com/baldurk/swig/archive/

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MQRENDERDOC}
CMAKE_ARGS+=	-DQT_QMAKE_EXECUTABLE:PATH=${QMAKE} \
		-DRENDERDOC_SWIG_PACKAGE:FILEPATH=${DISTDIR}/renderdoc-modified-7.zip
.endif

.include <bsd.port.mk>
