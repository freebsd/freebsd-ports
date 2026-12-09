PORTNAME=	remark42
DISTVERSIONPREFIX=	v
DISTVERSION=	1.19.0
CATEGORIES=	www

MAINTAINER=	delphij@FreeBSD.org
COMMENT=	Privacy-focused lightweight commenting engine
WWW=		https://remark42.com/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe go:1.27+,modules
USE_GITHUB=	yes
GH_ACCOUNT=	umputun
# The backend's modules are vendored upstream; these are for the widget's builder.
GH_TUPLE=	evanw:esbuild:v0.28.2:esbuild/frontend/build/vendor/github.com/evanw/esbuild \
		golang:sys:v0.50.0:golang_sys/frontend/build/vendor/golang.org/x/sys
USE_RC_SUBR=	remark

GO_PKGNAME=	github.com/${GH_ACCOUNT}/${PORTNAME}/backend
GO_TARGET=	app:${PREFIX}/libexec/${PORTNAME}
GO_BUILDFLAGS=	-ldflags "-s -w -X main.revision=${DISTVERSION}"

SUB_FILES=	pkg-message
SUB_LIST+=	REMARK_DATADIR=${REMARK_DATADIR} \
		REMARK_PIDDIR=${REMARK_PIDDIR} \
		REMARK_USER=${REMARK_USER}

PLIST_FILES=	libexec/${PORTNAME}

REMARK_DATADIR?=	/var/db/${PORTNAME}
REMARK_PIDDIR=		/var/run/${PORTNAME}/
REMARK_USER?=		www

post-extract:
	${INSTALL_DATA} ${FILESDIR}/frontend-build-modules.txt \
		${WRKSRC}/frontend/build/vendor/modules.txt

# The widget is compiled with esbuild by a Go program; Node is not used.
pre-build:
	cd ${WRKSRC}/frontend/build && ${SETENV} ${MAKE_ENV} ${GO_ENV} GOPROXY=off \
		${GO_CMD} build -mod=vendor -o ${WRKDIR}/frontend-build .
	${WRKDIR}/frontend-build -app ${WRKSRC}/frontend
	${RM} -r ${WRKSRC}/backend/app/cmd/web
	${CP} -R ${WRKSRC}/frontend/public ${WRKSRC}/backend/app/cmd/web

do-build:
	cd ${WRKSRC}/backend && ${SETENV} ${MAKE_ENV} ${GO_ENV} GOPROXY=off ${GO_CMD} build ${GO_BUILDFLAGS} \
		-o ${GO_WRKDIR_BIN}/${PORTNAME} ./app

.include <bsd.port.mk>
