PORTNAME=	rhtvision
DISTVERSION=	2.2.3
CATEGORIES=	devel

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Complete C++ Text User Interface (TUI) library
WWW=		https://sourceforge.net/projects/tvision/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		gmake perl5 shebangfix
USE_CXXSTD=	gnu++98 # does not build with C++11 or later (bug 219275).
USE_GCC=	yes
USE_GITHUB=	yes
GH_ACCOUNT=	set-soft
GH_PROJECT=	tvision
GH_TAGNAME=	v2.2.3-26-g197ea680
USE_LDCONFIG=	yes

SHEBANG_FILES=	tvision/config.pl tvision/confignt.pl tvision/conflib.pl \
		tvision/linux/compress

HAS_CONFIGURE=	yes

CONFIGURE_ARGS=	--no-libs-here \
		--prefix=${STAGEDIR}${PREFIX} \
		--real-prefix=${PREFIX}
CONFIGURE_ENV=	AR=${LOCALBASE}/bin/gcc-ar${GCC_DEFAULT}

MAKE_ARGS+=	-e \
		RHIDE_AR="${LOCALBASE}/bin/gcc-ar${GCC_DEFAULT}" \
		RHIDE_GCC="${LOCALBASE}/bin/gcc${GCC_DEFAULT}"

CFLAGS+=	-fpermissive -I${LOCALBASE}/include
LDFLAGS+=	-L${LOCALBASE}/lib

EXTRACT_AFTER_ARGS=	${_DIST_EXCLUDES:S,^,--exclude ,}

BUILD_WRKSRC=		${WRKSRC}/tvision
CONFIGURE_WRKSRC=	${WRKSRC}/tvision
INSTALL_WRKSRC=		${WRKSRC}/tvision

PLIST_SUB=	VERSION=${DISTVERSION} \
		VERSION_MAJOR=${DISTVERSION:R:R}

OPTIONS_DEFINE=	NLS X11
OPTIONS_SUB=	yes

NLS_USES=		gettext
NLS_CONFIGURE_OFF=	--no-intl

X11_USES=		xorg
X11_USE=		XORG=x11,xmu
X11_CONFIGURE_ON=	--with-pthread \
			--x-include=${LOCALBASE}/include \
			--x-lib=${LOCALBASE}/lib
X11_CONFIGURE_OFF=	--X11lib=no

_DIST_EXCLUDES=	rhide_bin djgpp doc redhat

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/rhtv-config \
		${STAGEDIR}${PREFIX}/lib/librhtv.so

.include <bsd.port.mk>
