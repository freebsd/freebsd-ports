PORTNAME=	kew
DISTVERSIONPREFIX=	v
DISTVERSION=	4.4.5
CATEGORIES=	multimedia

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Command-line music player with the terminal user interface (TUI)
WWW=		https://kewplayer.com/ \
		https://github.com/ravachol/kew

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libchafa.so:graphics/chafa \
		libcurl.so:ftp/curl \
		libfaad.so:audio/faad \
		libfftw3f.so:math/fftw3-float \
		libogg.so:audio/libogg \
		libopus.so:audio/opus \
		libopusfile.so:audio/opusfile \
		libtag.so:audio/taglib \
		libvorbis.so:audio/libvorbis

USES=		desktop-file-utils gettext-runtime gmake gnome pkgconfig
USE_GNOME=	glib20

USE_GITHUB=	yes
GH_ACCOUNT=	ravachol

MAKE_ARGS=	CC=${CC} PREFIX=${PREFIX}

.include <bsd.port.mk>
