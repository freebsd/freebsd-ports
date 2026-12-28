PORTNAME=	mullvad-vpn-gui
DISTVERSION=	2026.6
PORTREVISION=	1
CATEGORIES=	security net

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Graphical client for the Mullvad VPN service
WWW=		https://mullvad.net/vpn

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE.md

ONLY_FOR_ARCHS=	amd64

BUILD_DEPENDS=	rsvg-convert:graphics/librsvg2-rust
RUN_DEPENDS=	mullvad-vpn>=2026.6_1:security/mullvad-vpn

USES=		electron:45,run nodejs:build npm:npm
USE_GITHUB=	yes
GH_ACCOUNT=	mullvad
GH_PROJECT=	mullvadvpn-app

NO_ARCH=	yes
SUB_FILES=	mullvad-vpn mullvad-vpn.desktop
SUB_LIST=	ELECTRON_VER_MAJOR=${ELECTRON_VER_MAJOR}

PLIST_FILES=	${ICON_SIZES:@s@share/icons/hicolor/${s}x${s}/apps/mullvad-vpn.png@} \
		bin/mullvad-vpn \
		share/applications/mullvad-vpn.desktop \
		share/icons/hicolor/scalable/apps/mullvad-vpn.svg

NPM_EXTRACT_WRKSRC=	${WRKSRC}/desktop
NPM_FETCH_FLAGS+=	--os=freebsd --cpu=${NPM_NODEJS_ARCH}
NPM_PREFETCH_ARCHS=	${ONLY_FOR_ARCHS}

GUI_WRKSRC=	${WRKSRC}/desktop/packages/mullvad-vpn
LOGO=		${GUI_WRKSRC}/assets/images/logo-icon.svg
ICON_SIZES=	128 256 512

post-patch:
	@${REINPLACE_CMD} -e 's|%%LOCALBASE%%|${LOCALBASE}|' \
		${GUI_WRKSRC}/src/main/linux-desktop-entry.ts \
		${GUI_WRKSRC}/src/main/proc.ts

do-build:
	@cd ${GUI_WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		NODE_ENV=production ${NPM_CMDNAME} run build:vite
	@cd ${GUI_WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		node -e "require('./tasks/utils.cjs').copyAssetsToBuildDirectory()"
	@cd ${WRKSRC}/desktop && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		node ${FILESDIR}/runtime-modules.mjs @grpc/grpc-js \
		google-protobuf > ${WRKDIR}/runtime-modules
.for s in ${ICON_SIZES}
	rsvg-convert -w ${s} -h ${s} -o ${WRKDIR}/${s}.png ${LOGO}
.endfor

do-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	${PRINTF} '{\n  "name": "mullvad-vpn",\n  "productName": "Mullvad VPN",\n  "version": "%s.0",\n  "type": "module",\n  "main": "build/main.js",\n  "desktopName": "mullvad-vpn.desktop"\n}\n' \
		${DISTVERSION} > ${STAGEDIR}${DATADIR}/package.json
	${INSTALL_DATA} ${GUI_WRKSRC}/changes.txt ${STAGEDIR}${DATADIR}
	cd ${GUI_WRKSRC} && ${COPYTREE_SHARE} build ${STAGEDIR}${DATADIR}
	while read dir; do \
		${MKDIR} ${STAGEDIR}${DATADIR}/$${dir} && \
		${TAR} -cf - -C ${WRKSRC}/desktop/$${dir} --exclude ./node_modules \
			--exclude '*.d.ts' --exclude '*.map' . | \
			${TAR} -xf - -C ${STAGEDIR}${DATADIR}/$${dir} || exit 1; \
	done < ${WRKDIR}/runtime-modules
	${INSTALL_SCRIPT} ${WRKDIR}/mullvad-vpn ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKDIR}/mullvad-vpn.desktop ${STAGEDIR}${DESKTOPDIR}
.for s in ${ICON_SIZES}
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/icons/hicolor/${s}x${s}/apps
	${INSTALL_DATA} ${WRKDIR}/${s}.png \
		${STAGEDIR}${PREFIX}/share/icons/hicolor/${s}x${s}/apps/mullvad-vpn.png
.endfor
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/icons/hicolor/scalable/apps
	${INSTALL_DATA} ${LOGO} \
		${STAGEDIR}${PREFIX}/share/icons/hicolor/scalable/apps/mullvad-vpn.svg

post-install:
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} -s ${DATADIR_REL} -not -type d >> ${TMPPLIST}

.include <bsd.port.mk>
