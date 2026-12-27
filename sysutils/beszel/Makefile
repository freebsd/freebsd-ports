PORTNAME=	beszel
DISTVERSIONPREFIX=	v
DISTVERSION=	0.21.2
CATEGORIES=	sysutils

MAINTAINER=	freebsd@hackacad.net
COMMENT=	Lightweight server monitoring hub with web dashboard
WWW=		https://beszel.dev/ \
		https://github.com/henrygd/beszel

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	JS build toolchain not available on other arches

BUILD_DEPENDS=	tailwindcss:www/tailwindcss4

USES=		go:1.27+,modules nodejs:24,build npm:npm,build
USE_RC_SUBR=	beszel

GO_MODULE=	github.com/henrygd/beszel
GO_TARGET=	./internal/cmd/hub:beszel
GO_BUILDFLAGS=	-tags=no_self_update
CGO_ENABLED=	0

NPM_EXTRACT_WRKSRC=	${WRKSRC}/internal/site

SUB_FILES=	newsyslog.conf.sample pkg-message

USERS=		beszel
GROUPS=		beszel

PLIST_FILES=	"@sample(root,wheel,0600) etc/beszel/hub.env.sample" \
		bin/beszel \
		"@sample etc/newsyslog.conf.d/beszel.conf.sample"

# npm installs optional native modules only for the target os and cpu, so
# the node_modules archive differs per architecture.
NPM_FETCH_FLAGS+=	--os=freebsd --cpu=${NPM_NODEJS_ARCH}
NPM_PREFETCH_ARCHS=	${ONLY_FOR_ARCHS}

_SITE_MODULES=	${NPM_EXTRACT_WRKSRC}/node_modules

# Tailwind CSS is compiled by www/tailwindcss4 instead of the vite plugin,
# which needs the oxide and lightningcss native modules that npm only
# publishes for freebsd-x64. Drop those so nothing can load them.
post-patch:
	${RM} -r ${_SITE_MODULES}/@tailwindcss/oxide-freebsd-* \
		${_SITE_MODULES}/lightningcss-freebsd-*

pre-build:
	cd ${NPM_EXTRACT_WRKSRC} && ${SETENVI} ${WRK_ENV} \
		${LOCALBASE}/bin/tailwindcss -i src/index.css -o ${WRKDIR}/index.css
	${MV} ${WRKDIR}/index.css ${NPM_EXTRACT_WRKSRC}/src/index.css
	@${ECHO_MSG} "===>  Building web assets"
	cd ${NPM_EXTRACT_WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		npm_config_offline=true npm_config_update_notifier=false \
		${NPM_CMDNAME} run build

post-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/etc/beszel
	${INSTALL_DATA} ${FILESDIR}/hub.env.sample ${STAGEDIR}${PREFIX}/etc/beszel/
	${MKDIR} ${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d
	${INSTALL_DATA} ${WRKDIR}/newsyslog.conf.sample \
		${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d/beszel.conf.sample

# Maintainer note: make makesum only fetches the node_modules archive for
# the host; fetch the other one first with
#	make fetch ARCH=<other> NO_CHECKSUM=yes

.include <bsd.port.mk>
