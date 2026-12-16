PORTNAME=	cosmic-comp
DISTVERSIONPREFIX=	epoch-
DISTVERSION=	1.8.0
PORTREVISION=	1
CATEGORIES=	x11-wm wayland

MAINTAINER=	jo.sh@tutanota.com
COMMENT=	Compositor for the COSMIC desktop environment
WWW=		https://github.com/pop-os/cosmic-comp

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

NOT_FOR_ARCHS=	armv6 armv7 i386 powerpc powerpcspe
NOT_FOR_ARCHS_REASON=	overflows a 32-bit usize in src/shell/mod.rs

LIB_DEPENDS=	libudev.so:devel/libudev-devd \
		libdisplay-info.so:sysutils/libdisplay-info \
		libseat.so:sysutils/seatd \
		libinput.so:x11/libinput \
		libxkbcommon.so:x11/libxkbcommon
RUN_DEPENDS=	mesa-dri>0:graphics/mesa-dri \
		vulkan-loader>0:graphics/vulkan-loader \
		Xwayland:x11-servers/xwayland

USES=		cargo gl xorg
USE_GITHUB=	yes
USE_GL=		gbm
USE_XORG=	pixman
GH_ACCOUNT=	pop-os
GH_TUPLE=	pop-os:iced:c781ff6199715f5650411c7ac625d4e1929bfdfb:iced/../${WRKSRC_crate_iced:T}/iced
CARGO_FEATURES=	--no-default-features # disable systemd
PLIST_FILES=	bin/${PORTNAME} \
		share/cosmic/com.system76.CosmicSettings.Shortcuts/v1/defaults/keybindings.ron \
		share/cosmic/com.system76.CosmicSettings.WindowRules/v1/tiling_exception_defaults/tiling-exceptions.ron \
		share/wayland-sessions/${PORTNAME:S/-comp//}.desktop

.if ${MACHINE_ARCH} == i386 || ${MACHINE_ARCH:Marmv?}
# https://github.com/rust-lang/rust/issues/85598
LTO_UNSAFE=	yes
CARGO_ENV+=	CARGO_PROFILE_RELEASE_LTO=false
.endif

post-patch:
# XXX Strip double / to help "make cargo-crates"
	@${REINPLACE_CMD} -e 's,\(smithay\)//,\1/,' \
		-e 's,\(pop-os\)//,\1/,' \
		${WRKSRC}/Cargo.lock
.if 0 # breaks epoch-1.0.0-beta.1
# XXX Drop [patch.<url>] section to help "make cargo-configure"
	@${REINPLACE_CMD} -e '/\[patch/,$$d' \
		${WRKSRC}/Cargo.toml
.endif
# /sys by default is a symlink to /usr/src/sys
	@${REINPLACE_CMD} -e 's,/sys,${LINUXBASE}&,' \
		${WRKSRC}/src/backend/kms/surface/timings.rs \
		${WRKSRC}/src/debug.rs \
		${WRKSRC}/src/utils/env.rs
# https://github.com/RazrFalcon/fontdb/issues/61
	@${REINPLACE_CMD} -e 's,/usr/share,${DATADIR:H},' \
		-e 's,/etc,${LOCALBASE}&,' \
		${WRKSRC_crate_fontdb}/src/lib.rs

post-install:
# Install extras similar to ${WRKSRC}/Makefile
.for f in ${PLIST_FILES:Nbin/*:T:S,^,data/,}
	${MKDIR} ${STAGEDIR}${PREFIX}/${PLIST_FILES:M*${f:T}:H}
	${INSTALL_DATA} ${WRKSRC}/${f} \
		${STAGEDIR}${PREFIX}/${PLIST_FILES:M*${f:T}}
.endfor

.include <bsd.port.mk>
