PORTNAME=	vtracer
DISTVERSION=	1.0.0
CATEGORIES=	graphics

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Raster to Vector Graphics Converter
WWW=		https://www.visioncortex.org/vtracer/ \
		https://github.com/visioncortex/vtracer

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo

USE_GITHUB=	yes
GH_ACCOUNT=	visioncortex

CARGO_CRATES=	adler2-2.0.1 \
		aliasable-0.1.3 \
		anstream-1.0.0 \
		anstyle-1.0.14 \
		anstyle-parse-1.0.0 \
		anstyle-query-1.1.5 \
		anstyle-wincon-3.0.11 \
		arrayref-0.3.9 \
		arrayvec-0.7.8 \
		autocfg-1.5.1 \
		base64-0.22.1 \
		bit-vec-0.6.3 \
		bitflags-1.3.2 \
		bitflags-2.13.1 \
		bytemuck-1.25.2 \
		byteorder-lite-0.1.0 \
		cfg-if-1.0.4 \
		clap-4.6.4 \
		clap_builder-4.6.2 \
		clap_derive-4.6.4 \
		clap_lex-1.1.0 \
		color_quant-1.1.0 \
		colorchoice-1.0.5 \
		core_maths-0.1.1 \
		crc32fast-1.5.0 \
		crunchy-0.2.4 \
		data-url-0.3.2 \
		dssim-core-3.4.0 \
		either-1.16.0 \
		euclid-0.22.14 \
		fax-0.2.7 \
		fdeflate-0.3.7 \
		flate2-1.1.9 \
		flo_curves-0.3.1 \
		flo_curves-0.8.0 \
		float-cmp-0.9.0 \
		fontconfig-parser-0.5.8 \
		fontdb-0.23.0 \
		gif-0.13.3 \
		gif-0.14.2 \
		half-2.7.1 \
		heck-0.4.1 \
		heck-0.5.0 \
		image-0.25.10 \
		image-webp-0.2.4 \
		imagesize-0.13.0 \
		imgref-1.12.2 \
		is_terminal_polyfill-1.70.2 \
		itertools-0.8.2 \
		itertools-0.11.0 \
		itertools-0.14.0 \
		kurbo-0.11.3 \
		libc-0.2.189 \
		libm-0.2.16 \
		log-0.4.33 \
		memmap2-0.9.11 \
		miniz_oxide-0.8.9 \
		moxcms-0.8.1 \
		num-traits-0.2.19 \
		once_cell_polyfill-1.70.2 \
		ouroboros-0.17.2 \
		ouroboros_macro-0.17.2 \
		pico-args-0.5.0 \
		png-0.17.16 \
		png-0.18.1 \
		proc-macro-error-1.0.4 \
		proc-macro-error-attr-1.0.4 \
		proc-macro2-1.0.107 \
		pxfm-0.1.30 \
		qoi-0.4.1 \
		quick-error-2.0.1 \
		quote-1.0.47 \
		resvg-0.45.1 \
		rgb-0.8.53 \
		roots-0.0.6 \
		roots-0.0.8 \
		roxmltree-0.20.0 \
		rustybuzz-0.20.1 \
		simd-adler32-0.3.10 \
		simplecss-0.2.2 \
		siphasher-1.0.3 \
		slotmap-1.1.1 \
		smallvec-1.15.2 \
		static_assertions-1.1.0 \
		strict-num-0.1.1 \
		strsim-0.11.1 \
		svgtypes-0.15.3 \
		syn-1.0.109 \
		syn-2.0.119 \
		syn-3.0.3 \
		tiff-0.11.3 \
		tiny-skia-0.11.4 \
		tiny-skia-path-0.11.4 \
		tinyvec-1.12.0 \
		tinyvec_macros-0.1.1 \
		ttf-parser-0.25.1 \
		unicode-bidi-0.3.18 \
		unicode-bidi-mirroring-0.4.0 \
		unicode-ccc-0.4.0 \
		unicode-ident-1.0.24 \
		unicode-properties-0.1.4 \
		unicode-script-0.5.8 \
		unicode-vo-0.1.0 \
		usvg-0.45.1 \
		utf8parse-0.2.2 \
		version_check-0.9.5 \
		visioncortex-0.9.3 \
		weezl-0.1.12 \
		windows-link-0.2.1 \
		windows-sys-0.61.2 \
		xmlwriter-0.1.0 \
		zerocopy-0.8.55 \
		zerocopy-derive-0.8.55 \
		zune-core-0.4.12 \
		zune-core-0.5.1 \
		zune-jpeg-0.4.21 \
		zune-jpeg-0.5.15

PLIST_FILES=	bin/${PORTNAME}

do-install:
	# binaries (workaround for error: found a virtual manifest at `xx` instead of a package manifest)
	${INSTALL_PROGRAM} \
		${WRKDIR}/target/release/${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
