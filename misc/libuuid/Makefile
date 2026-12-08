PORTNAME=	libuuid
DISTVERSIONPREFIX=	v
DISTVERSION=	2.42.4
CATEGORIES=	misc

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Library to generate or parse 128-bit Universally Unique IDs (UUIDs)
WWW=		https://github.com/util-linux/util-linux

LICENSE=	BSD-3-Clause-Tso
LICENSE_FILE=	${WRKSRC}/Documentation/licenses/COPYING.BSD-3-Clause

USES=		bison cpe meson pkgconfig tar:xz
CPE_VENDOR=	kernel
CPE_PRODUCT=	util-linux

USE_GITHUB=	yes
GH_ACCOUNT=	util-linux
GH_PROJECT=	util-linux

USE_LDCONFIG=	yes
HAS_SYMBOL_VERSION=	${PREFIX}/lib/libuuid.so.1.3.0
# disable all Meson features because the project has gazillion of them and we only need one
MESON_ARGS=	--auto-features=disabled \
		-Dallow-32bit-time=true \
		-Dbuild-libuuid=enabled \
		-Ddefault_library=both \
		-Dprogram-tests=false

OPTIONS_DEFINE=		MANPAGES
OPTIONS_DEFAULT=	MANPAGES
OPTIONS_SUB=		yes
MANPAGES_BUILD_DEPENDS=	asciidoctor:textproc/rubygem-asciidoctor

.include <bsd.port.mk>
