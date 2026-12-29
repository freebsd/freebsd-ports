PORTNAME=	rustingstrata
DISTVERSIONPREFIX=	v
DISTVERSION=	1.8.9
CATEGORIES=	misc

MAINTAINER=	dendem1980@gmail.com
COMMENT=	Pure-Rust inference engine for Qwen/DeepSeek/GLM GGUF models
WWW=		https://github.com/RustingStudio/RustingStrata

LICENSE=	RSL10
LICENSE_NAME=	RustingStrata License 1.0
LICENSE_FILE=	${WRKSRC}/LICENSE.md
LICENSE_PERMS=	dist-mirror pkg-mirror no-pkg-sell auto-accept

LIB_DEPENDS=	libonig.so:devel/oniguruma \
		libshaderc_shared.so:graphics/shaderc \
		libvulkan.so:graphics/vulkan-loader

USES=		cargo
CARGO_BUILDDEP=	any-version
USE_GITHUB=	yes
GH_ACCOUNT=	RustingStudio
GH_PROJECT=	RustingStrata
PLIST_FILES=	bin/rustingstrata

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/rustingstrata

.include <bsd.port.mk>
