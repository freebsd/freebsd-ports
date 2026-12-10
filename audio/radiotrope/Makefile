PORTNAME=	radiotrope
DISTVERSION=	g20261206
PORTREVISION=	0
CATEGORIES=	audio

MAINTAINER=	nivit@FreeBSD.org
COMMENT=	AI agent-enabled internet radio player
WWW=		https://github.com/goten002/radiotrope

LICENSE=	0BSD Apache-2.0 BSD-2-Clause BSD-3-Clause BSL-1.0 FDK-AAC \
		GPL-3.0-only ISCL LGPL-2.1-or-later LGPL-3.0-only MIT \
		Unicode-3.0 Unlicense WTFPL Zlib
LICENSE_COMB=	multi
LICENSE_NAME_FDK-AAC=	Fraunhofer FDK AAC Codec Library
LICENSE_TEXT_FDK-AAC=	See https://spdx.org/licenses/FDK-AAC.html
LICENSE_PERMS_FDK-AAC=	dist-mirror pkg-mirror auto-accept

BUILD_DEPENDS=	gmake:devel/gmake
LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libfontconfig.so:x11-fonts/fontconfig

USES=		cargo ssl
USE_GITHUB=	yes
GH_ACCOUNT=	goten002
GH_TAGNAME=	5d5a94d

CARGO_INSTALL_PATH=	crates/radiotrope-app crates/radiotrope-cli \
			crates/radiotrope-probe

MAKE_ENV=	FREEBSD_PORT=on \
		RADIOTROPE_UPDATES=off

post-install:
	@cd ${WRKSRC} && \
		${SETENVI} ${MAKE_ENV} DESTDIR=${STAGEDIR} ${GMAKE} install

.include <bsd.port.mk>
