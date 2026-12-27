PORTNAME=	radiotrope
DISTVERSION=	g20261217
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
		libfontconfig.so:x11-fonts/fontconfig \
		libxkbcommon.so:x11/libxkbcommon
RUN_DEPENDS=	alsa-plugins>=1.2.12:audio/alsa-plugins

USES=		cargo gl
USE_GITHUB=	yes
GH_ACCOUNT=	goten002
GH_TAGNAME=	1c7a0fa
USE_GL=		gl

CARGO_INSTALL_PATH=	crates/radiotrope-app crates/radiotrope-cli \
			crates/radiotrope-probe

MAKE_ENV=	RADIOTROPE_UPDATES=off

OPTIONS_DEFINE=	AAC DBUS
OPTIONS_DEFAULT=	DBUS

AAC_RUN_DEPENDS=	fdk-aac>=3.0.0:audio/fdk-aac
DBUS_RUN_DEPENDS=	dbus-run-session:devel/dbus

post-build:
	@cd ${WRKSRC} && \
		${SETENV} ${MAKE_ENV} ${CARGO_ENV} DESTDIR=${STAGEDIR} ${GMAKE} generated

post-install:
	@cd ${WRKSRC} && \
		${SETENV} ${MAKE_ENV} ${CARGO_ENV} DESTDIR=${STAGEDIR} ${GMAKE} install

.include <bsd.port.mk>
