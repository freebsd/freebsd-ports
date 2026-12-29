PORTNAME=	bulwark-lite
DISTVERSION=	1.26.3
CATEGORIES=	mail www
MASTER_SITES=	https://github.com/bulwarkmail/webmail/releases/download/${DISTVERSION}/ \
		https://github.com/bulwarkmail/webmail/releases/download/${DISTVERSION}/bulwark-lite-stalwart.zip?dummy=/:stalwart \
		https://raw.githubusercontent.com/bulwarkmail/webmail/${DISTVERSION}/LICENSE?dummy=/:license \
		https://raw.githubusercontent.com/bulwarkmail/webmail/${DISTVERSION}/NOTICE?dummy=/:notice
DISTFILES=	${DISTNAME}${EXTRACT_SUFX} \
		${_STALWART_DISTFILE}:stalwart \
		${_LICENSE_DISTFILE}:license \
		${_NOTICE_DISTFILE}:notice
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	jsi@jules.de
COMMENT=	Static JMAP webmail client, served by any web server
WWW=		https://bulwarkmail.org/

LICENSE=	AGPL-3.0-only
LICENSE_FILE=	${DISTDIR}/${_LICENSE_DISTFILE}

USES=		cpe zip
CPE_VENDOR=	bulwarkmail
CPE_PRODUCT=	webmail
EXTRACT_AFTER_ARGS=	-d ${WRKSRC}
NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	bulwark-lite-stalwart pkg-message
SUB_LIST=	BUNDLE=${_STALWART_BUNDLE}

PORTDOCS=	LITE-README.md
PORTEXAMPLES=	Caddyfile.example nginx.conf.example

OPTIONS_DEFINE=	DOCS EXAMPLES

BULWARK_LITE_DBDIR?=	/var/db/${PORTNAME}

# Runtime configuration, edited by the administrator
_CONFIG_FILES=	config.json policy.json
# Files for other hosts (Netlify, Cloudflare Pages) and the documentation
_EXTRA_FILES=	_headers _redirects ${PORTDOCS} ${PORTEXAMPLES}

# Application bundle for Stalwart: upstream ships it under the same name for
# every release. bulwark-lite-stalwart merges it with the local files in
# ${ETCDIR}/stalwart into ${_STALWART_BUNDLE}, for Stalwart to load.
_STALWART_DISTFILE=	${PORTNAME}-stalwart-${DISTVERSION}${EXTRACT_SUFX}
_STALWART_BUNDLE=	${BULWARK_LITE_DBDIR}/${PORTNAME}-stalwart.zip

# Neither archive contains the license or the notices for the bundled
# third-party material (MIT, CC-BY 4.0, OFL 1.1): fetch both from the tag.
_LICENSE_DISTFILE=	${PORTNAME}-LICENSE-${DISTVERSION}
_NOTICE_DISTFILE=	${PORTNAME}-NOTICE-${DISTVERSION}

post-extract:
	${UNZIP_NATIVE_CMD} -p ${DISTDIR}/${_STALWART_DISTFILE} config.json | \
		${SED} -e '/"_comment"/s|: ".*"|: "Bulwark Lite for Stalwart. Edit, then run bulwark-lite-stalwart to rebuild ${_STALWART_BUNDLE}. An empty jmapServerUrl means the Stalwart server that serves this page."|' \
		> ${WRKDIR}/stalwart-config.json

do-install:
	@${MKDIR} ${STAGEDIR}${WWWDIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR}
.for f in ${_CONFIG_FILES}
	${MV} ${STAGEDIR}${WWWDIR}/${f} ${STAGEDIR}${WWWDIR}/${f}.sample
.endfor
	${RM} ${_EXTRA_FILES:S|^|${STAGEDIR}${WWWDIR}/|}
	@${MKDIR} ${STAGEDIR}${DATADIR} ${STAGEDIR}${ETCDIR}/stalwart \
		${STAGEDIR}${_STALWART_BUNDLE:H}
	${INSTALL_DATA} ${DISTDIR}/${_STALWART_DISTFILE} \
		${STAGEDIR}${DATADIR}/${PORTNAME}-stalwart.zip
	${INSTALL_DATA} ${DISTDIR}/${_NOTICE_DISTFILE} ${STAGEDIR}${DATADIR}/NOTICE
	${INSTALL_DATA} ${WRKDIR}/stalwart-config.json \
		${STAGEDIR}${ETCDIR}/stalwart/config.json.sample
	${INSTALL_SCRIPT} ${WRKDIR}/bulwark-lite-stalwart \
		${STAGEDIR}${PREFIX}/sbin

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

do-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${PORTEXAMPLES:S|^|${WRKSRC}/|} ${STAGEDIR}${EXAMPLESDIR}

post-install:
	@cd ${STAGEDIR}${PREFIX} && ${FIND} ${WWWDIR_REL} -type f \
		! -name "*.sample" | ${SORT} >> ${TMPPLIST}
# Next.js leaves the build ID directory under _next empty
	@cd ${STAGEDIR}${PREFIX} && ${FIND} ${WWWDIR_REL} -type d -empty | \
		${SORT} | ${SED} -e 's|^|@dir |' >> ${TMPPLIST}
.for f in ${_CONFIG_FILES}
	@${ECHO_CMD} "@sample ${WWWDIR_REL}/${f}.sample" >> ${TMPPLIST}
.endfor
	@${ECHO_CMD} "sbin/bulwark-lite-stalwart" >> ${TMPPLIST}
	@${ECHO_CMD} "${DATADIR_REL}/${PORTNAME}-stalwart.zip" >> ${TMPPLIST}
	@${ECHO_CMD} "${DATADIR_REL}/NOTICE" >> ${TMPPLIST}
	@${ECHO_CMD} "@sample ${ETCDIR_REL}/stalwart/config.json.sample" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${ETCDIR_REL}/stalwart" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${_STALWART_BUNDLE:H}" >> ${TMPPLIST}
	@${ECHO_CMD} "@postexec %D/sbin/bulwark-lite-stalwart" >> ${TMPPLIST}
	@${ECHO_CMD} "@postunexec ${RM} ${_STALWART_BUNDLE}" >> ${TMPPLIST}

.include <bsd.port.mk>
