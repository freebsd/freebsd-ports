PORTNAME=	wsjtz
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.24
PORTEPOCH=	1
#PORTREVISION=	1
CATEGORIES=	comms hamradio
#MASTER_SITES=	SF/wsjt-z/Source

MAINTAINER=	hamradio@FreeBSD.org
COMMENT=	Clone of WSJT-X software with additional features
WWW=		https://github.com/sq9fve/wsjt-z

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

PATCH_DEPENDS=	dos2unix:converters/dos2unix
BUILD_DEPENDS=	${LOCALBASE}/share/xsl/docbook:textproc/docbook-xsl \
		a2x:textproc/asciidoc \
		asciidoctor:textproc/rubygem-asciidoctor \
		boost-libs>0:devel/boost-libs \
		libtool:devel/libtool
LIB_DEPENDS=	libboost_log_setup.so:devel/boost-libs \
		libfftw3.so:math/fftw3 \
		libfftw3f.so:math/fftw3-float \
		libhamlib.so:comms/hamlib \
		libreadline.so:devel/readline

USES=		cmake compiler:c++14-lang fortran makeinfo pkgconfig qt:5
USE_QT=         buildtools:build concurrent core gui linguisttools:build \
		multimedia network printsupport qmake:build serialport sql \
		sql-sqlite3 testlib websockets widgets

USE_GITHUB=	yes
GH_ACCOUNT=	sq9fve
GH_PROJECT=	wsjt-z

CMAKE_ARGS+=    -DCMAKE_PREFIX_PATH+=${LOCALBASE}/${PORTNAME:S/z/x/}/lib \
		-DLOCALBASE::STRING="${LOCALBASE}" \
		-DUsb_LIBRARY=/usr/lib/libusb.so \
		-DOpenMP_Fortran_FLAGS=-fopenmp \
		-DOpenMP_Fortran_LIB_NAMES=gomp \
		-DHAVE_MATH=FALSE \
		-DLIBM_LIBRARIES=m

#                -DCAMKE_INSTALL_DATAROOTDIR="${DOCSDIR_REL}"
FFLAGS+=        -fallow-argument-mismatch -fopenmp
FCFLAGS=        -fopenmp
LDFLAGS+=	-Wl,-z,execstack

# for detailed debugging uncomment the next line
#CMAKE_ARGS+=   --debug-output --trace

CONFLICTS=	wsjtx

DATADIR=	${PREFIX}/share/${PORTNAME:S/z/x/}
DOCSDIR=	${PREFIX}/share/doc/${PORTNAME:S/z/x/}

#WRKSRC=		${WRKDIR}/${PORTNAME:S/z/x/}

PLIST_SUB=	PORTVERSION="${PORTVERSION}"

OPTIONS_DEFINE=	DOCS
OPTIONS_SUB=	yes

pre-patch:
	${FIND} ${WRKSRC} -type f -not -name '*.png' \
		-exec dos2unix {} > /dev/null 2>&1 \;

post-install:
.for f in fcal fmeasure fmtave fst4sim ft8code jt4code jt65code jt9 jt9code \
	message_aggregator msk144code q65code q65sim udp_daemon wsjtx wsprd
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/${f}
.endfor

post-install-DOCS-off:
	${RM} -r ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
