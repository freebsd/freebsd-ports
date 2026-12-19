PORTNAME=	cdrdao
DISTVERSION=	1_3_0
CATEGORIES=	sysutils audio
MASTER_SITES=	https://github.com/${PORTNAME}/${PORTNAME}/releases/download/rel_${DISTVERSION}/ \
		SF/${PORTNAME}/rel_${DISTVERSION}
DISTNAME=	${PORTNAME}-${PORTVERSION}

MAINTAINER=	jhale@FreeBSD.org
COMMENT=	Record CD-R[W]s in disk-at-once mode
WWW=		https://cdrdao.sourceforge.net/ \
		https://github.com/cdrdao/cdrdao

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c++17-lang gettext-tools gmake iconv \
		localbase pkgconfig tar:bzip2

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--with-gcdmaster=no

OPTIONS_DEFINE=		FLAC LAME MP3 VORBIS
OPTIONS_DEFAULT=	FLAC LAME MP3 VORBIS
OPTIONS_SUB=		yes

FLAC_LIB_DEPENDS=	libFLAC++.so:audio/flac \
			libao.so:audio/libao \
			libsamplerate.so:audio/libsamplerate
FLAC_CONFIGURE_OFF=	--with-flac-support=no

LAME_LIB_DEPENDS=	libmp3lame.so:audio/lame
LAME_CONFIGURE_OFF=	--with-lame=no

MP3_LIB_DEPENDS=	libao.so:audio/libao \
			libmad.so:audio/libmad
MP3_CONFIGURE_OFF=	--with-mp3-support=no

VORBIS_LIB_DEPENDS=	libao.so:audio/libao \
			libvorbisfile.so:audio/libvorbis
VORBIS_CONFIGURE_OFF=	--with-ogg-support=no

post-patch:
.for i in cdrdao.man main.cc
	@${REINPLACE_CMD} -e 's|%%PREFIX%%|${PREFIX}|g' ${WRKSRC}/dao/${i}
.endfor
.for i in toc2cddb.1 toc2cue.1
	@${REINPLACE_CMD} -e 's|1\.2\.2||g' ${WRKSRC}/utils/${i}
.endfor

.include <bsd.port.mk>
