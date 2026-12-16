PORTNAME=	shadps4
DISTVERSIONPREFIX=	v.
DISTVERSION=	0.21.0
CATEGORIES=	emulators

MAINTAINER=	kenrap@FreeBSD.org
COMMENT=	PlayStation 4 emulator
WWW=		https://shadps4.net/

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	spirv-headers>0:graphics/spirv-headers \
		vulkan-headers>0:graphics/vulkan-headers
LIB_DEPENDS=	libavformat.so:multimedia/ffmpeg \
		libboost_thread.so:devel/boost-libs \
		libfmt.so:devel/libfmt \
		libfreetype.so:print/freetype2 \
		libminiupnpc.so:net/miniupnpc \
		libopenal.so:audio/openal-soft \
		libpng.so:graphics/png \
		libuuid.so:misc/libuuid \
		libxxhash.so:devel/xxhash

USES=		cmake compiler:c++23-lang pkgconfig sdl xorg

USE_GITHUB=	yes
GH_ACCOUNT=	shadps4-emu
GH_PROJECT=	shadPS4

GH_TUPLE=	shadexternals:CLI11:12ba4ac4:cli11/externals/CLI11 \
		shadexternals:ImGuiFileDialog:57a1c6a6:imguifiledialog/externals/ImGuiFileDialog \
		shadps4-emu:ext-LibAtrac9:946e05a9:extlibatrac9/externals/LibAtrac9 \
		abseil:abseil-cpp:76bb2432:abseilcpp/externals/abseil-cpp \
		shadexternals:cpp-httplib:28f8264d:cpphttplib/externals/cpp-httplib \
		HowardHinnant:date:a45ea7c1:date/externals/date \
		shadps4-emu:ext-discord-rpc:19f66e6d:extdiscordrpc/externals/discord-rpc \
		Tencent:rapidjson:d621dc9:rapidjson/externals/discord-rpc/thirdparty/rapidjson \
		google:googletest:ba96d0b:googletest/externals/discord-rpc/thirdparty/rapidjson/thirdparty/gtest \
		jiixyj:epoll-shim:18159584:epollshim/externals/epoll-shim \
		shadps4-emu:ext-boost:ca6f230e:extboost/externals/ext-boost \
		shadps4-emu:ext-wepoll:d3bb8103:extwepoll/externals/ext-wepoll \
		shadps4-emu:ext-ffmpeg-core:94dde08c:extffmpegcore/externals/ffmpeg-core \
		shadps4-emu:ext-fmt:ec73fb72:extfmt/externals/fmt \
		freetype:freetype:b91f75bd:freetype/externals/freetype \
		nyorain:dlg:395ccad2c:dlg/externals/freetype/subprojects/dlg \
		KhronosGroup:glslang:ba164044:glslang/externals/glslang \
		ROCm:half:1ddada22:half/externals/half \
		shadps4-emu:ext-hwinfo:8660006e:exthwinfo/externals/hwinfo \
		shadexternals:imgui:7e1b65d2:imgui/externals/imgui \
		nlohmann:json:55f93686:json/externals/json \
		pnggroup:libpng:c1cc0f3f:libpng/externals/libpng \
		shadexternals:libressl:b0504086:libressl/externals/libressl \
		shadexternals:libusb:d087ea86:libusb/externals/libusb \
		Neargye:magic_enum:a413fcc9:magic_enum/externals/magic_enum \
		shadexternals:mesa-kosmickrisp:52d87b35:mesakosmickrisp/externals/mesa-kosmickrisp \
		shadexternals:mesa:b23137f:mesa/externals/mesa-kosmickrisp/externals/mesa \
		lieff:minimp3:7b590fdc:minimp3/externals/minimp3 \
		miniupnp:miniupnp:bf4215a7:miniupnp/externals/miniupnp \
		richgel999:miniz:174573d6:miniz/externals/miniz \
		shadexternals:openal-soft:83ea7236:openalsoft/externals/openal-soft \
		shadexternals:protobuf:5917ee22:protobuf/externals/protobuf \
		zeux:pugixml:caade5a2:pugixml/externals/pugixml \
		Tessil:robin-map:4ec1bf19:robinmap/externals/robin-map \
		shadexternals:sdl3:d5af35e3:sdl3/externals/sdl3 \
		shadps4-emu:sirit:fc2b42d5:sirit/externals/sirit \
		KhronosGroup:SPIRV-Headers:2acb319:spirvheaders/externals/sirit/externals/SPIRV-Headers \
		gabime:spdlog:b8944a4b:spdlog/externals/spdlog \
		ToruNiina:toml11:a01fe3b4:toml11/externals/toml11 \
		alex-shpak:hugo-book:2f64607:hugobook/externals/toml11/docs/themes/hugo-book \
		doctest:doctest:ae7a135:doctest/externals/toml11/tests/extlib/doctest \
		nlohmann:json:8c391e0:toml11json/externals/toml11/tests/extlib/json \
		shadps4-emu:tracy:143a53d1:tracy/externals/tracy \
		GPUOpen-LibrariesAndSDKs:VulkanMemoryAllocator:f378e7b3:vulkanmemoryallocator/externals/vma \
		KhronosGroup:Vulkan-Headers:ee3b5caa:vulkanheaders/externals/vulkan-headers \
		KhronosGroup:Vulkan-Loader:466498bc:vulkanloader/externals/vulkan-loader \
		herumi:xbyak:44a72f36:xbyak/externals/xbyak \
		Cyan4973:xxHash:953a09ab:xxhash/externals/xxhash \
		shadexternals:ZArchive:965b66c8:zarchive/externals/zarchive \
		shadps4-emu:ext-zlib-ng:fd0d263c:extzlibng/externals/zlib-ng \
		shadexternals:zstd:5c7b7bad:zstd/externals/zstd \
		zyantific:zydis:120e0e70:zydis/externals/zydis \
		zyantific:zycore-c:38d4f02:zycorec/externals/zydis/dependencies/zycore

# externals/aacdec/fdk-aac comes from AOSP googlesource, not GitHub. Its
# archives are not byte-reproducible, hence the normalizing FETCH_CMD.
FDK_AAC_SHA=	ee76460efbdb147e26d804c798949c23f174460b
MASTER_SITES+=	https://android.googlesource.com/platform/external/aac/+archive/:fdkaac
DISTFILES+=	${FDK_AAC_SHA}.tar.gz:fdkaac
FETCH_CMD=	${SH} ${PORTSDIR}/Tools/scripts/fetch-normalize.sh

USE_SDL=	sdl3
USE_XORG=	ice sm x11 xext

CMAKE_ARGS=	-DENABLE_DISCORD_RPC=ON \
		-DENABLE_SYSTEM_LIBRARIES=ON \
		-DENABLE_UPDATER=OFF \
		-DSIRIT_USE_SYSTEM_SPIRV_HEADERS=ON \
		-DTRACY_ENABLE=OFF

CXXFLAGS+=	-fexperimental-library

PLIST_FILES=	bin/shadps4

.include <bsd.port.pre.mk>

# Vendored headers and strict dialects restrict base symbol visibility on
# 15.x, hiding isascii() and MAP_ANONYMOUS.
.if ${OSVERSION} < 1600000
CXXFLAGS+=	-D_XOPEN_SOURCE=700 -D__BSD_VISIBLE=1
.endif

post-extract:
	@${MKDIR} ${WRKSRC}/externals/aacdec/fdk-aac
	${TAR} -xf ${DISTDIR}/${FDK_AAC_SHA}.tar.gz -C ${WRKSRC}/externals/aacdec/fdk-aac

post-configure:
.if ${OSVERSION} < 1600000
	${PATCH} -d ${WRKSRC} < ${FILESDIR}/compat-patch-externals_protobuf_upb_port_def.inc
.endif

.include <bsd.port.post.mk>
