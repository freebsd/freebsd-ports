PORTNAME=	libdiscid
DISTVERSION=	0.7.0
CATEGORIES=	audio
MASTER_SITES=	https://github.com/metabrainz/${PORTNAME}/releases/download/v${DISTVERSION}/ \
		https://data.musicbrainz.org/pub/musicbrainz/${PORTNAME}/

MAINTAINER=	jhale@FreeBSD.org
COMMENT=	Library for creating MusicBrainz DiscIDs
WWW=		https://musicbrainz.org/doc/libdiscid

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cmake:testing
USE_LDCONFIG=	yes

CMAKE_ON=	ENABLE_USE_HTTPS
# Full test requires an optical drive device at /dev/cd0 and just about
# any audio CD to be in the drive.
CMAKE_TESTING_TARGET=	check

PLIST_SUB=	SHLIB_VERSION=${DISTVERSION}

.include <bsd.port.mk>
