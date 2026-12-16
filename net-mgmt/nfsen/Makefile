PORTNAME=	nfsen
PORTVERSION=	1.3.12
DISTVERSIONPREFIX=	v
CATEGORIES=	net-mgmt

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Web based frontend to nfdump netflow collector
WWW=		https://github.com/phaag/nfsen

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/BSD-license.txt

RUN_DEPENDS=	nfdump>=1.7:net-mgmt/nfdump \
		p5-Mail-Tools>=0:mail/p5-Mail-Tools \
		p5-Socket6>=0:net/p5-Socket6 \
		p5-TimeDate>=0:devel/p5-TimeDate \
		rrdtool>=0:databases/rrdtool

USES=		cpe iconv perl5 php shebangfix
CPE_VENDOR=	nfsen
CPE_PRODUCT=	nfsen
USE_GITHUB=	yes
GH_ACCOUNT=	phaag
USE_PHP=	session sockets
USE_RC_SUBR=	nfsen

SHEBANG_FILES=	bin/nfsen bin/nfsend bin/RebuildHierarchy.pl bin/testPlugin
perl_OLD_CMD=	%%PERL%%

REINPLACE_ARGS=	-i ''
NO_ARCH=	yes
NO_BUILD=	yes
SUB_FILES=	pkg-message
SUB_LIST+=	"CONFDIR=${PREFIX}/etc" \
		"LIBEXECDIR=${PREFIX}/libexec/${PORTNAME}" \
		"NFSENOWN=${NFSENOWN}" \
		"PORTNAME=${PORTNAME}" \
		"PORTVERSION=${PORTVERSION}" \
		"PREFIX=${PREFIX}" \
		"WWWDIR=${WWWDIR}"

PKGMESSAGE=	${WRKDIR}/pkg-message
PLIST_SUB+=	PORTNAME=${PORTNAME}
PLIST_SUB+=	NFSENOWN=${NFSENOWN}

NFSENOWN?=	www
REINPLACE_LIST=	bin/testPlugin bin/RebuildHierarchy.pl bin/nfsen bin/nfsend \
		etc/nfsen-dist.conf libexec/NfConf.pm
FIND_EXPR=	! -name \._* -prune

post-patch:
.for nfsenfile in ${REINPLACE_LIST}
	@${REINPLACE_CMD} -i '' ${_SUB_LIST_TEMP} ${WRKSRC}/${nfsenfile}
.endfor
.for perlfile in ${SHEBANG_FILES}
	@${REINPLACE_CMD} -i '' "s|perl -w$$|perl|" ${WRKSRC}/${perlfile}
.endfor
	${CP} ${FILESDIR}/conf.php ${WRKSRC}
	@${REINPLACE_CMD} -i '' ${_SUB_LIST_TEMP} ${WRKSRC}/conf.php
	@${REINPLACE_CMD} -i '' "s|/usr/bin/perl|${perl_CMD}|" ${WRKSRC}/libexec/Nfcomm.pm

do-install:
	${INSTALL} -d ${STAGEDIR}/${PREFIX}/var/${PORTNAME}/profiles-data/live
	${INSTALL} -d ${STAGEDIR}/${PREFIX}/var/${PORTNAME}/profiles-stat/live
	${INSTALL} -d ${STAGEDIR}/${PREFIX}/var/${PORTNAME}/profiles/live
	${INSTALL} -d ${STAGEDIR}/${PREFIX}/var/${PORTNAME}/filters
	${INSTALL} -d ${STAGEDIR}/${PREFIX}/var/${PORTNAME}/run
	${INSTALL} -d ${STAGEDIR}/${PREFIX}/libexec/${PORTNAME}/plugins
	${INSTALL} -d ${STAGEDIR}/${WWWDIR}/plugins
	(cd ${WRKSRC}/bin && ${INSTALL_SCRIPT} * ${STAGEDIR}/${PREFIX}/bin/)
	${INSTALL_DATA} ${WRKSRC}/etc/nfsen-dist.conf ${STAGEDIR}/${PREFIX}/etc/
	(cd ${WRKSRC}/html && ${COPYTREE_SHARE} . ${STAGEDIR}/${WWWDIR}/ "${FIND_EXPR}")
	(cd ${WRKSRC}/plugins/frontend/ && ${COPYTREE_SHARE} . ${STAGEDIR}/${WWWDIR}/plugins/ "${FIND_EXPR}")
	(cd ${WRKSRC}/libexec && ${INSTALL_SCRIPT} * ${STAGEDIR}/${PREFIX}/libexec/${PORTNAME}/)
	(cd ${WRKSRC}/plugins/backend && ${COPYTREE_SHARE} . ${STAGEDIR}/${PREFIX}/libexec/${PORTNAME}/plugins/ "${FIND_EXPR}")
	${INSTALL_DATA} ${WRKSRC}/installer-items/CopyRecursive.pm ${STAGEDIR}/${PREFIX}/libexec/${PORTNAME}/
	${INSTALL_DATA} ${WRKSRC}/installer-items/RRDconvertv1.pm ${STAGEDIR}/${PREFIX}/libexec/${PORTNAME}/
	${INSTALL_DATA} ${WRKSRC}/conf.php ${STAGEDIR}/${WWWDIR}
	@${ECHO_MSG} "Configure your ${LOCALBASE}/etc/nfsen.conf to have necessary sources ";
	@${ECHO_MSG} "Then run 'nfsen reconfig' to correctly setup source, RRD, and profile files";

.include <bsd.port.mk>
