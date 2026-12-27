PORTNAME=	pi-coding-agent
DISTVERSION=	1.11.0
CATEGORIES=	misc

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Minimal, extensible coding agent for the terminal
WWW=		https://pi.dev/ \
		https://github.com/earendil-works/pi

LICENSE=	MIT

FETCH_DEPENDS=	jq:textproc/jq \
		npm:www/npm \
		${LOCALBASE}/share/certs/ca-root-nss.crt:security/ca_root_nss
RUN_DEPENDS=	bash:shells/bash \
		fd:sysutils/fd \
		git:devel/git \
		npm:www/npm \
		rg:textproc/ripgrep

USES=		cpe nodejs:run
CPE_VENDOR=	earendil-works
CPE_PRODUCT=	pi

NO_ARCH=	yes
NO_BUILD=	yes

CONFLICTS_INSTALL=	cln

PLIST_FILES=	bin/pi

PACKAGE_NAME=	@earendil-works/${PORTNAME}
APPDIR=		${PREFIX}/lib/node_modules/${PACKAGE_NAME}
CHUNKDIR=	${STAGEDIR}${APPDIR}/dist/bundle/chunks

FETCH_SCRIPT=	${PORTSDIR}/Tools/scripts/npmjs-fetch-with-dependencies.sh

do-fetch:
	@if ! [ -f ${DISTDIR}/${DISTNAME}${EXTRACT_SUFX} ]; then \
		${SETENV} TMPDIR=${WRKDIR} LOCALBASE=${LOCALBASE} ${FETCH_SCRIPT} \
			${PACKAGE_NAME} ${DISTVERSION} \
			${FILESDIR}/package-lock.json \
			${DISTDIR}/${DISTNAME}${EXTRACT_SUFX}; \
	fi

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib
	@cd ${WRKSRC} && \
		${COPYTREE_SHARE} node_modules ${STAGEDIR}${PREFIX}/lib
	@${RM} -r ${STAGEDIR}${APPDIR}/examples/extensions/doom-overlay \
		${STAGEDIR}${APPDIR}/node_modules/.bin \
		${STAGEDIR}${APPDIR}/node_modules/@earendil-works/pi-tui/native \
		${STAGEDIR}${PREFIX}/lib/node_modules/.bin
	@for s in 'resolvedPath.includes("/npm/")||resolvedPath.includes("/node_modules/")?"npm":"unknown"' \
		'Update $${target.installSpec} using the package manager, wrapper, or source checkout that provides this installation.'; do \
		${GREP} -rqF "$$s" ${CHUNKDIR} || { \
			${ECHO_MSG} "===> string gone from the bundle: $$s"; \
			${FALSE}; \
		}; \
	done
	${GREP} -rlF -e 'resolvedPath.includes("/node_modules/")' \
		-e 'using the package manager, wrapper, or source checkout' ${CHUNKDIR} | \
		${XARGS} ${REINPLACE_CMD} -i '' \
		-e 's|resolvedPath.includes("/npm/")\|\|resolvedPath.includes("/node_modules/")?"npm":"unknown"|"unknown"|' \
		-e 's|Update $${target.installSpec} using the package manager, wrapper, or source checkout that provides this installation.|Update with: pkg upgrade ${PKGBASE}|'
	@for s in 'resolvedPath.includes("/node_modules/")' \
		'using the package manager, wrapper, or source checkout'; do \
		! ${GREP} -rqF "$$s" ${CHUNKDIR} || { \
			${ECHO_MSG} "===> string left in the bundle: $$s"; \
			${FALSE}; \
		}; \
	done
	@${MKDIR} ${STAGEDIR}${PREFIX}/bin
	@${ECHO_CMD} '#!/bin/sh' > ${STAGEDIR}${PREFIX}/bin/pi
	@${ECHO_CMD} 'exec ${LOCALBASE}/bin/node ${APPDIR}/dist/bundle/cli.js "$$@"' \
		>> ${STAGEDIR}${PREFIX}/bin/pi
	@${CHMOD} ${BINMODE} ${STAGEDIR}${PREFIX}/bin/pi

post-install:
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} lib/node_modules \( -type f -o -type l \) | ${SORT} >> ${TMPPLIST}

.include <bsd.port.mk>
