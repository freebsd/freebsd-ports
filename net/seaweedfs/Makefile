PORTNAME=	seaweedfs
DISTVERSION=	4.55
PORTREVISION=	1
CATEGORIES=	net sysutils

MAINTAINER=	drtr0jan@yandex.ru
COMMENT=	Distributed Object Store and Filesystem
WWW=		https://seaweedfs.com/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe go:modules

USE_RC_SUBR=	seaweedfs

GO_MODULE=	github.com/seaweedfs/seaweedfs@v0.0.0-20261123030105-a98c9e27185c
GO_TARGET=	./weed
GO_BUILDFLAGS=	-ldflags "-s -w -X github.com/seaweedfs/seaweedfs/weed/util/version.COMMIT=${GO_MODULE:C/.*-//}"
CGO_CFLAGS=	-I.

SEAWEEDFS_DIR?=		/var/db/${PORTNAME}
SEAWEEDFS_USER?=	${PORTNAME}
SEAWEEDFS_GROUP?=	${PORTNAME}

SUB_FILES=	pkg-message
SUB_LIST=	GROUP=${SEAWEEDFS_GROUP} \
		SEAWEEDFS_DIR=${SEAWEEDFS_DIR} \
		USER=${SEAWEEDFS_USER}

.if ${SEAWEEDFS_USER} == ${PORTNAME}
USERS=		${SEAWEEDFS_USER}
.endif
.if ${SEAWEEDFS_GROUP} == ${PORTNAME}
GROUPS=		${SEAWEEDFS_GROUP}
.endif

OPTIONS_DEFINE=		COMMANDS GOCDK RCLONE
OPTIONS_DEFAULT=	ELASTIC GOCDK RCLONE SQLITE
OPTIONS_GROUP=		FILERS
OPTIONS_GROUP_FILERS=	ELASTIC SQLITE TARANTOOL TIKV YDB
OPTIONS_SUB=		yes

COMMANDS_DESC=	SQL engine and PostgreSQL server (weed-db and weed-sql)
ELASTIC_DESC=	Elasticsearch support
FILERS_DESC=	Filer store engines
GOCDK_DESC=	Go CDK PubSub API support
RCLONE_DESC=	rsync for cloud storage backend
TARANTOOL_DESC=	Tarantool support
TIKV_DESC=	TiKV database support
YDB_DESC=	YDB support

COMMANDS_VARS=	GO_TARGET+="./cmd/weed-db ./cmd/weed-sql"
ELASTIC_VARS=	GO_TAGS+=elastic
GOCDK_VARS=	GO_TAGS+=gocdk
RCLONE_VARS=	GO_TAGS+=rclone
SQLITE_VARS=	GO_TAGS+=sqlite
TARANTOOL_VARS=	GO_TAGS+=tarantool
TIKV_VARS=	GO_TAGS+=tikv
YDB_VARS=	GO_TAGS+=ydb

.include <bsd.port.options.mk>

.if !empty (GO_TAGS)
GO_BUILDFLAGS+=	-tags "${GO_TAGS}"
.endif

post-build:
.for cfg in master filer security replication notification
	${WRKDIR}/bin/weed scaffold -config ${cfg} -output ${WRKDIR}/
.endfor

post-install:
	${MKDIR} ${STAGEDIR}${ETCDIR}
.for cfg in filer master notification replication security
	${INSTALL_DATA} ${WRKDIR}/${cfg}.toml \
		${STAGEDIR}${ETCDIR}/${cfg}.toml.sample
.endfor

.include <bsd.port.mk>
