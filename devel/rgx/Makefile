PORTNAME=	rgx
DISTVERSIONPREFIX=	v
DISTVERSION=	0.14.6
PORTREVISION=	0
CATEGORIES=	devel

MAINTAINER=	nivit@FreeBSD.org
COMMENT=	Regex debugger for the terminal
WWW=		https://github.com/brevity1swos/rgx

LICENSE=	Apache-2.0 BSL-1.0 MIT MPL-2.0 Unicode-3.0 Unicode-DFS-2016 \
		Unlicense WTFPL Zlib
LICENSE_COMB=	multi

USES=		cargo

USE_GITHUB=	yes
GH_ACCOUNT=	brevity1swos

OPTIONS_DEFINE=	DOCS PCRE2

PCRE2_DESC=	${PCRE_DESC} (version 2)

PCRE2_LIB_DEPENDS=	libpcre2-posix.so:devel/pcre2
PCRE2_VARS=		CARGO_FEATURES+=pcre2-engine

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	(cd ${WRKSRC}/docs && ${COPYTREE_SHARE} . ${STAGEDIR}${DOCSDIR})

.include <bsd.port.mk>
