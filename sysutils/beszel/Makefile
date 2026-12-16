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

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	web UI build needs npm native modules not published for other FreeBSD architectures

BUILD_DEPENDS=	esbuild:devel/esbuild

USES=		go:1.27+,modules nodejs:24,build npm:npm,build
USE_RC_SUBR=	beszel

GO_MODULE=	github.com/henrygd/beszel
GO_TARGET=	./internal/cmd/hub:beszel
GO_BUILDFLAGS=	-tags=no_self_update
CGO_ENABLED=	0

NPM_EXTRACT_WRKSRC=	${WRKSRC}/internal/site

# Vite uses the esbuild from ports; its version must match the one in
# package-lock.json (0.28.2).
MAKE_ENV+=	ESBUILD_BINARY_PATH=${LOCALBASE}/bin/esbuild

SUB_FILES=	newsyslog.conf.sample pkg-message

USERS=		beszel
GROUPS=		beszel

PLIST_FILES=	"@sample(root,wheel,0600) etc/beszel/hub.env.sample" \
		bin/beszel \
		"@sample etc/newsyslog.conf.d/beszel.conf.sample"

# Drop the prebuilt esbuild executables from the npm tarball so that the build
# cannot fall back to them.
post-patch:
	${FIND} ${WRKSRC}/internal/site/node_modules \
		-path '*/@esbuild/freebsd-*/bin/esbuild' -delete

# The web UI is compiled from source and embedded into the Go binary.
pre-build:
	@${ECHO_MSG} "===>  Building web assets"
	cd ${WRKSRC}/internal/site && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		npm_config_offline=true npm_config_update_notifier=false \
		npm run build

post-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/etc/beszel
	${INSTALL_DATA} ${FILESDIR}/hub.env.sample ${STAGEDIR}${PREFIX}/etc/beszel/
	${MKDIR} ${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d
	${INSTALL_DATA} ${WRKDIR}/newsyslog.conf.sample \
		${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d/beszel.conf.sample

.include <bsd.port.mk>
