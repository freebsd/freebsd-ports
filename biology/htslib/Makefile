PORTNAME=	htslib
DISTVERSION=	1.25
CATEGORIES=	biology devel
MASTER_SITES=	https://github.com/samtools/${PORTNAME}/releases/download/${DISTVERSION}/

MAINTAINER=	freebsd@alteholz.de
COMMENT=	C library for high-throughput sequencing data formats
WWW=		https://www.htslib.org/ \
		https://github.com/samtools/htslib/

LICENSE=	BSD3CLAUSE MIT
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS+=	${TEST_DEPENDS} # workaround for `poudriere testport`
LIB_DEPENDS=	libdeflate.so:archivers/libdeflate
TEST_DEPENDS=	bash:shells/bash

USES=			autoreconf cpe gmake localbase:ldflags perl5 python:test shebangfix tar:bz2
USE_LDCONFIG=		yes
USE_PERL5=		test

SHEBANG_GLOB=		*.pl *.py *.sh

GNU_CONFIGURE=		yes

MAKE_ARGS=		${MAKE_ARGS_${ARCH}}
MAKE_ARGS_armv6=	HTS_HAVE_NEON=
MAKE_ARGS_armv7=	HTS_HAVE_NEON=
TEST_TARGET=		test

PLIST_SUB=		PORTVERSION="${PORTVERSION}"
PORTEXAMPLES=		*

OPTIONS_DEFINE=		CURL EXAMPLES PLUGINS
OPTIONS_DEFAULT=	CURL PLUGINS
OPTIONS_SUB=		yes

CURL_DESC=		Use libcurl for network file access (HTTPS and S3 support).
PLUGINS_DESC=		Enable external plugins for exotic file access, etc.

CURL_LIB_DEPENDS=		libcurl.so:ftp/curl
CURL_USES=			ssl
CURL_CONFIGURE_ENABLE=		libcurl
PLUGINS_CONFIGURE_ENABLE=	plugins

post-patch:
	@${REINPLACE_CMD} -e 's|python3|${PYTHON_CMD}|g' \
		${WRKSRC}/test/test_hfile_libcurl.c

post-install-EXAMPLES-on:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	cd ${WRKSRC}/samples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
