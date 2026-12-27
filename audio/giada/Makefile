PORTNAME=	giada
DISTVERSION=	1.6.1
PORTREVISION=	1
CATEGORIES=	audio

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Hardcore loop machine
WWW=		https://www.giadamusic.com/ \
		https://github.com/monocasual/giada

BROKEN_FreeBSD_14=		fails to find clang-scan-deps

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	nlohmann-json>0:devel/nlohmann-json
LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libatk-1.0.so:accessibility/at-spi2-core \
		libcurl.so:ftp/curl \
		libdbus-1.so:devel/dbus \
		libdecor-0.so:x11-toolkits/libdecor \
		libfftw3.so:math/fftw3 \
		libfmt.so:devel/libfmt \
		libfontconfig.so:x11-fonts/fontconfig \
		libfreetype.so:print/freetype2 \
		libharfbuzz.so:print/harfbuzz \
		libjack.so:audio/jack \
		libpng16.so:graphics/png \
		libpulse.so:audio/pulseaudio \
		librubberband.so:audio/rubberband \
		librtmidi.so:audio/rtmidi \
		libsamplerate.so:audio/libsamplerate \
		libsndfile.so:audio/libsndfile \
		libwayland-client.so:graphics/wayland \
		libwebkit2gtk-4.0.so:www/webkit2-gtk@40 \
		libxkbcommon.so:x11/libxkbcommon

USES=		cmake compiler:c++17-lang gettext-runtime gl gnome jpeg localbase pkgconfig xorg
USE_GITHUB=	yes
GH_ACCOUNT=	monocasual
GH_TUPLE=	cameron314:concurrentqueue:6dd38b8:concurrentqueue/src/deps/concurrentqueue \
		fltk:fltk:a9b1113:fltk/src/deps/fltk \
		juce-framework:JUCE:29396c2:juce/src/deps/juce \
		monocasual:geompp:b7ef442:geompp/src/deps/geompp \
		monocasual:mcl-audio-buffer:de184d0:mclaudiobuffer/src/deps/mcl-audio-buffer \
		monocasual:mcl-utils:ea5b1b5:mclutils/src/deps/mcl-utils \
		monocasual:realtime-model:0f5cf21:realtime_model/src/deps/realtime-model \
		monocasual:rtaudio:0f18dfd:rtaudio/src/deps/rtaudio \
		steinbergmedia:vst3sdk:cc2adc9:vst3sdk/src/deps/vst3sdk
USE_GNOME=	cairo gdkpixbuf glib20 gtk30 pango
USE_GL=		egl
USE_XORG=	ice sm x11 xcursor xext xfixes xft xinerama xpm xrender

CMAKE_ON=	CMAKE_SKIP_RPATH

PLIST_FILES=	bin/${PORTNAME} \
		share/applications/com.giadamusic.Giada.desktop \
		share/icons/hicolor/scalable/apps/com.giadamusic.Giada.svg \
		share/metainfo/com.giadamusic.Giada.metainfo.xml

.include <bsd.port.mk>
