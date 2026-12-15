PORTNAME=	lychee
DISTVERSIONPREFIX=	lychee-v
DISTVERSION=	0.21.0
PORTREVISION=	1
CATEGORIES=	www net

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Link checker
WWW=		https://github.com/lycheeverse/lychee

LICENSE=	Apache-2.0 MIT Unicode-3.0 Unicode-DFS-2016 BSD-3-Clause \
		BSD-2-Clause Zlib MPL-2.0
LICENSE_COMB=	multi
LICENSE_FILE_Apache-2.0=${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE-MIT
LICENSE_FILE_Unicode-3.0=	${WRKSRC}/cargo-crates/icu_properties-2.0.1/LICENSE
LICENSE_FILE_Unicode-DFS-2016=	${WRKSRC}/cargo-crates/unicode-ident-1.0.18/LICENSE-UNICODE
LICENSE_FILE_BSD-3-Clause=	${WRKSRC}/cargo-crates/sha1-0.6.1/LICENSE
LICENSE_FILE_BSD-2-Clause=	${WRKSRC}/cargo-crates/ip_network-0.4.1/LICENSE
LICENSE_FILE_Zlib=	${WRKSRC}/cargo-crates/const_format-0.2.35/LICENSE-ZLIB.md
LICENSE_FILE_MPL-2.0=	${WRKSRC}/cargo-crates/ascii_utils-0.9.3/LICENSE_MPL-2.0.txt

USES=		cargo ssl
USE_GITHUB=	yes
GH_ACCOUNT=	lycheeverse

PLIST_FILES=	bin/lychee

CARGO_INSTALL_PATH=	lychee-bin
LYCHEE_GIT_DATE=	2025-10-23

post-patch:
	@${REINPLACE_CMD} -e 's|%%LYCHEE_GIT_DATE%%|${LYCHEE_GIT_DATE}|g' \
		${WRKSRC}/lychee-bin/build.rs

.include <bsd.port.mk>
