PORTNAME=	rustls-ffi
DISTVERSIONPREFIX=	v
DISTVERSION=	0.15.7
PORTREVISION=	1
CATEGORIES=	security

MAINTAINER=	brnrd@FreeBSD.org
COMMENT=	FFI bindings for the rustls TLS library
WWW=		https://github.com/rustls/rustls-ffi

LICENSE=	APACHE20 ISCL MIT
LICENSE_COMB=	dual
LICENSE_FILE_APACHE20=	${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_ISCL=	${WRKSRC}/LICENSE-ISC
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE-MIT

BUILD_DEPENDS=	cargo-cbuild:devel/cargo-c \
		bindgen:devel/rust-bindgen-cli

USES=		cargo cpe
USE_LDCONFIG=	yes
CPE_VENDOR=	rustls_project
CPE_PRODUCT=	rustls
CPE_VERSION=	${CARGO_CRATES:Mrustls-[0-9]*:C/^rustls-//}

USE_GITHUB=	yes
GH_ACCOUNT=	rustls

PLIST_FILES=	include/rustls.h \
		lib/librustls.a \
		lib/librustls.so \
		lib/librustls.so.${DISTVERSION} \
		libdata/pkgconfig/rustls.pc

do-build:
	@${CARGO_CARGO_RUN} cbuild --verbose --verbose ${CARGO_BUILD_ARGS}

do-install:
	@${CARGO_CARGO_RUN} cinstall --verbose --verbose \
	    --destdir "${STAGEDIR}" \
	    --prefix "${PREFIX}" \
	    ${CARGO_INSTALL_ARGS}

.include <bsd.port.mk>
