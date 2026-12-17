PORTNAME=	certimate
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.40
CATEGORIES=	security www
MASTER_SITES+=	https://github.com/joneum/FreeBSD-Certimate/releases/download/${DISTVERSION}/:buildkit
DISTFILES+=	${PORTNAME}-buildkit-${DISTVERSION}.tar.xz:buildkit

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	ACME certificate automation with a web interface
WWW=		https://github.com/certimate-go/certimate

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	the build kit contains prebuilt amd64 binaries

USES=		go:1.26,modules nodejs:build
USE_GITHUB=	yes
GH_ACCOUNT=	certimate-go
USE_RC_SUBR=	${PORTNAME}

CGO_ENABLED=	0
MAKE_ENV+=	HOME=${WRKDIR}

SUB_FILES=	pkg-message
SUB_LIST=	USER=${USERS} GROUP=${GROUPS}

USERS=		certimate
GROUPS=		${USERS}

PLIST_FILES=	bin/${PORTNAME} \
		"@dir(${USERS},${GROUPS},0750) /var/db/${PORTNAME}"

post-extract:
	${MV} ${WRKDIR}/ui/node_modules ${WRKSRC}/ui/node_modules
	${MV} ${WRKDIR}/vendor ${WRKSRC}/vendor
	cd ${WRKSRC} && ${RM} -r internal/certacme/certifiers/sp_cmcccloud_dns.go \
		internal/certmgmt/deployers/sp_cmcccloud_cdn.go \
		internal/certmgmt/deployers/sp_cmcccloud_vlb.go \
		pkg/core/certifier/challengers/dns01/cmcccloud \
		pkg/core/certmgr/providers/cmcccloud-vlb \
		pkg/core/certmgr/providers-tester/cmcccloud-vlb \
		pkg/core/deployer/providers/cmcccloud-cdn \
		pkg/core/deployer/providers/cmcccloud-vlb \
		pkg/core/deployer/providers-tester/cmcccloud-cdn \
		pkg/core/deployer/providers-tester/cmcccloud-vlb \
		pkg/sdk3rd-trimmed/gitlab.ecloud.com

post-patch:
	@${REINPLACE_CMD} '/gitlab\.ecloud\.com/d' ${WRKSRC}/go.mod

pre-build:
	cd ${WRKSRC}/ui && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node node_modules/typescript/bin/tsc -b
	cd ${WRKSRC}/ui && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/node node_modules/vite/bin/vite.js build

post-install:
	@${MKDIR} ${STAGEDIR}/var/db/${PORTNAME}

.include <bsd.port.mk>
