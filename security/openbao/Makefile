PORTNAME=	openbao
DISTVERSIONPREFIX=	v
DISTVERSION=	2.7.4
CATEGORIES=	security
MASTER_SITES+=	https://raw.githubusercontent.com/${PORTNAME}/${PORTNAME}/${DISTVERSIONFULL}/
DISTFILES=	go.mod \
		api/auth/approle/go.mod \
		api/auth/kubernetes/go.mod \
		api/auth/userpass/go.mod \
		api/go.mod \
		internal/helper/stubbolt/go.mod \
		sdk/go.mod

MAINTAINER=	jake@metalrip.com
COMMENT=	Tool for securely accessing secrets
WWW=		https://openbao.org/

LICENSE=	MPL20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe go:modules
USE_GITHUB=	yes
USE_RC_SUBR=	${PORTNAME}

GO_MODULE=	github.com/${PORTNAME}/${PORTNAME}/v2
GO_TARGET=	:${BIN_NAME}
GO_BUILDFLAGS=	-ldflags="-s \
		-X ${GO_MODULE}/internal/version.GitCommit=${GITID} \
		-X ${GO_MODULE}/internal/version.BuildDate=${SOURCE_DATE_EPOCH} \
		-X ${GO_MODULE}/internal/version.fullVersion=${DISTVERSION}"

SUB_FILES=	pkg-message
SUB_LIST=	USER=${USERS} GROUP=${GROUPS}
USERS=		${PORTNAME}
GROUPS=		${PORTNAME}

PLIST_FILES=	bin/${BIN_NAME}

BIN_NAME=		bao
GITID=			d4c90227aed1b223f313500d5aaccef7c39fdc3f
SOURCE_DATE_EPOCH=	${TIMEEPOCHNOW:gmtime}
TIMEEPOCHNOW=		%Y-%m-%dT%H:%M:%SZ

.include <bsd.port.mk>
