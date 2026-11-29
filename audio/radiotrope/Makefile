PORTNAME=	radiotrope
DISTVERSION=	g20261122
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

LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libfontconfig.so:x11-fonts/fontconfig

USES=		cargo ssl
USE_GITHUB=	yes
GH_ACCOUNT=	goten002
GH_TAGNAME=	f1a1806

CARGO_INSTALL_PATH=	crates/radiotrope-app crates/radiotrope-cli \
			crates/radiotrope-probe

post-install:
.for size in 16 32 48 64 128 256
	${MKDIR} ${STAGEDIR}${PREFIX}/share/icons/hicolor/${size}x${size}/apps
	cd ${WRKSRC}/assets/icons && \
	${INSTALL_DATA} icon-${size}.png \
	${STAGEDIR}${PREFIX}/share/icons/hicolor/${size}x${size}/apps/${PORTNAME}.png
.endfor
	${MKDIR} ${STAGEDIR}${PREFIX}/share/applications
	${INSTALL_DATA} ${WRKSRC}/packaging/linux/radiotrope.desktop \
		${STAGEDIR}${PREFIX}/share/applications/

.include <bsd.port.mk>
