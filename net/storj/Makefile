PORTNAME=	storj
PORTVERSION=	1.167.1
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	net

MAINTAINER=	danfe@FreeBSD.org
COMMENT=	Decentralized cloud object storage
WWW=		https://storj.io/

LICENSE=	AGPLv3

USES=		go:modules
USE_GITHUB=	yes

.include "${.CURDIR}/Makefile.deps"

STORJ_CMDS=	certificates crashcollect identity jobq jobqtool \
		metric-receiver multinode satellite storagenode \
		storagenode-updater storj-admin storj-sim uplink \
		versioncontrol write-hashtbl

GO_TARGET=	${STORJ_CMDS:S,^,./cmd/,}
GO_LDFLAGS=	-X storj.io/common/version.buildRelease=true \
		-X storj.io/common/version.buildVersion=${PORTVERSION} \
		-X storj.io/common/version.buildCommitHash=22bc4cf \
		-X storj.io/common/version.buildTimestamp=${_GET_TSTAMP:sh}

post-stage:
# Avoid conflict with `graphics/mesa-demos'
	@${MV} ${STAGEDIR}${PREFIX}/bin/identity \
		${STAGEDIR}${PREFIX}/bin/${PORTNAME}-identity

_GET_TSTAMP=	TZ= ${STAT} -f %m ${WRKSRC}/.gitignore

.include <bsd.port.mk>
