PORTNAME=	lame
DISTVERSION=	4.1
CATEGORIES=	audio
MASTER_SITES=	SF/${PORTNAME:tl}/${PORTNAME:tl}/${DISTVERSION}

MAINTAINER=	netchild@FreeBSD.org
COMMENT=	Fast MP3 encoder kit
WWW=		http://lame.sourceforge.net/

LICENSE=	LGPL20+
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cpe iconv libtool pkgconfig
USE_LDCONFIG=	yes
CPE_VENDOR=	lame_project
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share

DOC_FILES=	API LICENSE README TODO USAGE

OPTIONS_DEFINE=	DECODER DOCS IPV6 MP3RTP MP3X NATIVE SNDFILE
OPTIONS_DEFAULT=DECODER DOCS IPV6 MP3RTP
OPTIONS_SUB=	yes

DECODER_DESC=	Decode MP3 input via libmpg123
MP3RTP_DESC=	Build mp3rtp, the RTP streaming encoder
MP3X_DESC=	Build mp3x, the GTK 4 frame analyzer

DECODER_LIB_DEPENDS=	libmpg123.so:audio/mpg123
DECODER_CONFIGURE_OFF=	--disable-decoder
IPV6_CONFIGURE_OFF=	--disable-ipv6
MP3RTP_CONFIGURE_ENABLE=	mp3rtp
MP3X_IMPLIES=		DECODER
MP3X_USES=		gnome
MP3X_USE=		GNOME=cairo,gtk40
MP3X_CONFIGURE_ENABLE=	mp3x
NATIVE_CONFIGURE_ENABLE=	native
SNDFILE_LIB_DEPENDS=	libsndfile.so:audio/libsndfile
SNDFILE_CONFIGURE_ON=	--with-fileio=sndfile

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libmp3lame.so.0

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
.for file in ${DOC_FILES}
	${INSTALL_DATA} ${WRKSRC}/${file} ${STAGEDIR}${DOCSDIR}
.endfor

# make install puts the HTML documentation into DOCSDIR whatever the option says.
post-install-DOCS-off:
	${RM} -r ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
