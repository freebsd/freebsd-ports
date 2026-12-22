PORTNAME=	rustingstrata
DISTVERSION=	g20261221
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
USE_GITHUB=	yes
GH_ACCOUNT=	RustingStudio
GH_PROJECT=	RustingStrata
GH_TAGNAME=	580833b7019968843660a7e52a5a76896325f77f
PLIST_FILES=	bin/rustingstrata

post-install:
# 1.4.2 уже ставит bin/rustingstrata; старое имя strata поддерживаем для совместимости
	@if [ -f ${STAGEDIR}${PREFIX}/bin/strata ]; then ${MV} ${STAGEDIR}${PREFIX}/bin/strata ${STAGEDIR}${PREFIX}/bin/rustingstrata; fi
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/rustingstrata

.include <bsd.port.mk>
