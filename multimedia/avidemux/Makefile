# assuming freebsd always has 16 byte aligned malloc as macos does. is this true?
# nls files not getting installed with nls=on. are they getting built?
# sync port options with current software options

PORTNAME=	avidemux
PORTVERSION=	${AVIDEMUX_VERSION}
PORTREVISION=	6
CATEGORIES=	multimedia

PATCH_SITES=	https://github.com/mean00/avidemux2/commit/
PATCHFILES=	9fbbb99a48fce833e817deae78b49cfb13691e0d.patch?full_index=1:-p1 \
		70c295ef096b31f49c518dca332272265ea8b4bf.patch?full_index=1:-p1 \
		f10df2804df787707d80a1e1869400946d844eaf.patch?full_index=1:-p1

COMMENT=	Simple GUI based video editor
WWW=		https://avidemux.org/

.include "${.CURDIR}/Makefile.common"

CMAKE_SOURCE_PATH=	${WRKSRC}/avidemux_core

post-configure: post-configure-common

post-install:
.for l in swscale.so.5 postproc.so.55 avutil.so.56 avcodec.so.58 avformat.so.58
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libADM6${l}
.endfor

.include <bsd.port.post.mk>
