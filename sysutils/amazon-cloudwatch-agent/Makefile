PORTNAME=	amazon-cloudwatch-agent
DISTVERSIONPREFIX=	v
DISTVERSION=	1.300074.1
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	olivier@FreeBSD.org
COMMENT=	Amazon CloudWatch Agent for metrics, logs and traces
WWW=		https://github.com/aws/amazon-cloudwatch-agent

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=		aarch64 amd64
ONLY_FOR_ARCHS_REASON=	upstream supports only amd64 and arm64; EC2 has no other architectures

USES=		go:modules
USE_RC_SUBR=	amazon-cloudwatch-agent

GO_MODULE=	github.com/aws/${PORTNAME}
GO_TARGET=	./cmd/amazon-cloudwatch-agent:${CWA_LIBEXECDIR}/amazon-cloudwatch-agent \
		./cmd/amazon-cloudwatch-agent-config-wizard:${CWA_LIBEXECDIR}/amazon-cloudwatch-agent-config-wizard \
		./cmd/config-downloader:${CWA_LIBEXECDIR}/config-downloader \
		./cmd/config-translator:${CWA_LIBEXECDIR}/config-translator \
		./cmd/start-amazon-cloudwatch-agent:${CWA_LIBEXECDIR}/start-amazon-cloudwatch-agent

SUB_FILES=	pkg-message
SUB_LIST=	CWA_LIBEXECDIR=${CWA_LIBEXECDIR} \
		CWA_LOGDIR=${CWA_LOGDIR} \
		CWA_RUNDIR=${CWA_RUNDIR}

USERS=		cwagent
GROUPS=		cwagent

PLIST_SUB=	CWA_LOGDIR=${CWA_LOGDIR} \
		CWA_RUNDIR=${CWA_RUNDIR}

CWA_LIBEXECDIR=	${PREFIX}/libexec/${PORTNAME}
CWA_LOGDIR=	/var/log/${PORTNAME}
CWA_RUNDIR=	/var/run/${PORTNAME}

post-patch:
	${CP} ${WRKSRC}/internal/util/user/userutil_linux.go \
		${WRKSRC}/internal/util/user/userutil_freebsd.go
	@${REINPLACE_CMD} -e 's,^//go:build linux$$,//go:build freebsd,' \
		${WRKSRC}/internal/util/user/userutil_freebsd.go
	@${REINPLACE_CMD} -e 's,^//go:build linux && go1.16$$,//go:build (linux || freebsd) \&\& go1.16,' \
		${WRKSRC}/internal/util/user/set_uid_gid.go
	@${REINPLACE_CMD} -e 's,^//go:build linux || darwin$$,& || freebsd,' \
		${WRKSRC}/cmd/start-amazon-cloudwatch-agent/path.go \
		${WRKSRC}/internal/util/user/userutil.go \
		${WRKSRC}/plugins/inputs/logfile/tail/file_deleting_checker.go \
		${WRKSRC}/tool/paths/paths_unix.go \
		${WRKSRC}/translator/cmdutil/credentials.go
	@${REINPLACE_CMD} \
		-e 's,/opt/aws/amazon-cloudwatch-agent/bin,${CWA_LIBEXECDIR},' \
		-e 's,/opt/aws/amazon-cloudwatch-agent/etc,${ETCDIR},' \
		-e 's,/opt/aws/amazon-cloudwatch-agent/logs,${CWA_LOGDIR},' \
		-e 's,/opt/aws/amazon-cloudwatch-agent/var,${CWA_RUNDIR},' \
		-e 's,"/opt/aws/amazon-cloudwatch-agent","${CWA_LIBEXECDIR}",' \
		-e 's,/usr/share/collectd,${LOCALBASE}/share/collectd,' \
		-e 's,/etc/collectd,${LOCALBASE}/etc/collectd,' \
		${WRKSRC}/internal/util/user/userutil.go \
		${WRKSRC}/tool/paths/paths_unix.go \
		${WRKSRC}/tool/util/util.go \
		${WRKSRC}/translator/translate/agent/ruleLogFile.go \
		${WRKSRC}/translator/translate/logs/util/file_state_folder.go \
		${WRKSRC}/translator/translate/metrics/metrics_collect/collectd/ruleCollectDAuthFile.go \
		${WRKSRC}/translator/translate/metrics/metrics_collect/collectd/ruleCollectDTypesDB.go \
		${WRKSRC}/translator/util/configutil.go

post-install:
	${ECHO_CMD} ${DISTVERSION} > ${STAGEDIR}${CWA_LIBEXECDIR}/CWAGENT_VERSION
	${INSTALL_DATA} ${WRKSRC}/packaging/opentelemetry-jmx-metrics.jar \
		${STAGEDIR}${CWA_LIBEXECDIR}
	${RLN} ${STAGEDIR}${CWA_LIBEXECDIR}/amazon-cloudwatch-agent-config-wizard \
		${STAGEDIR}${PREFIX}/bin/amazon-cloudwatch-agent-config-wizard
	@${MKDIR} ${STAGEDIR}${ETCDIR}/amazon-cloudwatch-agent.d
	${INSTALL_DATA} ${WRKSRC}/cfg/commonconfig/common-config.toml \
		${STAGEDIR}${ETCDIR}/common-config.toml.sample
	@${MKDIR} ${STAGEDIR}${CWA_LOGDIR} ${STAGEDIR}${CWA_RUNDIR}

.include <bsd.port.mk>
