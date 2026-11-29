PORTNAME=	schemesh
DISTVERSIONPREFIX=	v
DISTVERSION=	1.0.3
CATEGORIES=	shells

MAINTAINER=	ashish@FreeBSD.org
COMMENT=	Unix shell and Lisp REPL, fused together
WWW=		https://github.com/cosmos72/schemesh

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	chez-scheme:lang/chez-scheme
RUN_DEPENDS=	chez-scheme:lang/chez-scheme
LIB_DEPENDS=	liblz4.so:archivers/liblz4 \
		libuuid.so:misc/libuuid \
		libcurl.so:ftp/curl

USES=		gmake ncurses sqlite

USE_GITHUB=	yes
GH_ACCOUNT=	cosmos72
CFLAGS+=	-I${LOCALBASE}/include
LDFLAGS+=	-L${LOCALBASE}/lib
USE_LDCONFIG=	yes

PLIST_FILES=	bin/schemesh \
		bin/schemesh-script \
		bin/countdown \
		lib/schemesh/libschemesh_${DISTVERSION}.so

.include <bsd.port.options.mk>

.if ${ARCH:Mpowerpc64*}
# lang/chez-scheme is the libffi-enabled portable bytecode variant there
LIB_DEPENDS+=	libffi.so:devel/libffi
LDFLAGS+=	-lffi
.endif

post-patch:
	@${REINPLACE_CMD} -e 's,chezscheme,chez-scheme,' \
		${WRKSRC}/utils/find_chez_scheme_dir.sh
	@${REINPLACE_CMD} -r -e 's/^CC=cc/CC=${CC}/' \
		-e 's,^(prefix.+)(=.+)$$,\1= ${PREFIX},' \
		-e '/^LDFLAGS/s|$$| ${LDFLAGS}|' \
		-e '/^CFLAGS/s|$$| ${CFLAGS}|' \
		${WRKSRC}/Makefile
	# Patch for unit test due to patch above
	@${REINPLACE_CMD} -E -e \
		's,"Makefile" ("default.nix" "reflect"),"Makefile" "Makefile.bak" \1,' \
		${WRKSRC}/test/data3.ss

.include <bsd.port.mk>
