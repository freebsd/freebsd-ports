PORTNAME=	way-displays
DISTVERSION=	2.0.2
CATEGORIES=	x11 wayland

MAINTAINER=	jbeich@FreeBSD.org
COMMENT=	Auto Manage Your Wayland Displays
WWW=		https://github.com/alex-courtis/way-displays

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libepoll-shim.so:devel/libepoll-shim \
		libudev.so:devel/libudev-devd \
		libwayland-client.so:graphics/wayland \
		libyaml.so:textproc/libyaml \
		libinput.so:x11/libinput
TEST_DEPENDS=	cmocka>0:sysutils/cmocka

USES=		compiler:c11 gmake pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	alex-courtis
MAKEFILE=	GNUmakefile
MAKE_ENV=	VERSION="${DISTVERSIONFULL}"
MAKE_ARGS=	CC="${CC}" CXX="${CXX}" OFLAGS=
TEST_TARGET=	test
PLIST_FILES=	bin/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz \
		 share/man/man5/${PORTNAME}.5.gz \
		"@sample ${ETCDIR}/cfg.yaml.sample"

post-patch:
# Respect PREFIX for system-wide config
	@${REINPLACE_CMD} 's,/usr/local,${PREFIX},' \
		${WRKSRC}/src/cfg/file.c \
		${WRKSRC}/tst/tst-cfg.c
.if exists(/usr/include/sys/inotify.h)
# Silence warning about no longer used dependency
	@${REINPLACE_CMD} 's/ libinotify//' \
		${WRKSRC}/config.mk
.else
# XXX Drop after FreeBSD 14.4 EOL around 2026-12-31
# https://cgit.freebsd.org/src/commit/?id=3965de642c29
LIB_DEPENDS+=	libinotify.so:devel/libinotify
.endif

post-install:
# Let @sample handle default files under etc/
	@for f in ${STAGEDIR}${ETCDIR}/*; do \
		${MV} $$f $$f.sample; \
	done

.include <bsd.port.mk>
