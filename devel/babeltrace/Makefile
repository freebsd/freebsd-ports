PORTNAME=	babeltrace
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.1
CATEGORIES=	devel

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Tool and library to read, write and convert execution traces
WWW=		https://babeltrace.org

LICENSE=	MIT LGPL-2.1-only
LICENSE_COMB=	multi
LICENSE_FILE_LGPL-2.1-only=	${WRKSRC}/lgpl-2.1.txt
LICENSE_FILE_MIT=	${WRKSRC}/mit-license.txt
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		autoreconf:build bison compiler:c11 gmake gnome libtool \
		pathfix pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	efficios
USE_GNOME=	glib20
USE_LDCONFIG=	yes

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--disable-debug-info
CONFIGURE_ENV=	YACC="bison -y"

CFLAGS+=	-Wno-error=enum-conversion \
		-Wno-error=string-concatenation \
		-Wno-error=unused-but-set-variable
LDFLAGS+=	-L${LOCALBASE}/lib

DOCSDIR=	${PREFIX}/share/doc/${PORTNAME}2

PORTDOCS=	CONTRIBUTING.adoc ChangeLog README.adoc lgpl-2.1.txt std-ext-lib.txt

OPTIONS_DEFINE=	DOCS MANPAGES

MANPAGES_BUILD_DEPENDS=	a2x:textproc/asciidoc \
			xmlto:textproc/xmlto
MANPAGES_CONFIGURE_OFF=	--disable-man-pages

post-patch:
	@${REINPLACE_CMD} -e 's|LICENSE mit-license.txt gpl-2.0.txt||' \
		${WRKSRC}/Makefile.am

pre-configure:
	(cd ${WRKSRC}; ./bootstrap )

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libbabeltrace2-ctf-writer.so.0.0.0
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libbabeltrace2.so.0.0.0
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/babeltrace2/plugins/babeltrace-plugin-text.so
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/babeltrace2/plugins/babeltrace-plugin-ctf.so
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/babeltrace2/plugins/babeltrace-plugin-utils.so

.include <bsd.port.mk>
