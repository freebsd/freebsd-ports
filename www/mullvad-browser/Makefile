PORTNAME=	mullvad-browser
DISTVERSION=	16.0.4
CATEGORIES=	www wayland
MASTER_SITES=	TOR
MASTER_SITE_SUBDIR=	mullvadbrowser/${DISTVERSION}
DISTFILES=	src-firefox-mullvad-browser-${GECKO_TAG}${EXTRACT_SUFX} \
		mullvad-browser-linux-x86_64-${DISTVERSION}${EXTRACT_SUFX}

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Privacy-focused web browser made for use with a VPN
WWW=		https://mullvad.net/browser

LICENSE=	APACHE20 CC-BY-4.0 GPLv3+ MPL20 OFL11
LICENSE_COMB=	multi
LICENSE_FILE_APACHE20=	${WRKDIR}/${PORTNAME}/Browser/MullvadBrowser/Docs/Licenses/Noto-Fonts.txt
LICENSE_FILE_GPLv3+ =	${WRKDIR}/${PORTNAME}/Browser/MullvadBrowser/Docs/Licenses/uBlockOrigin.txt
LICENSE_FILE_MPL20=	${WRKSRC}/LICENSE
LICENSE_FILE_OFL11=	${WRKDIR}/${PORTNAME}/Browser/MullvadBrowser/Docs/Licenses/Noto-CJK-Font.txt

NOT_FOR_ARCHS=		i386
NOT_FOR_ARCHS_REASON=	fails to build: rust needs more address space than platform can provide

BUILD_DEPENDS=	nspr>=4.32:devel/nspr \
		nss>=3.125:security/nss \
		libevent>=2.1.8:devel/libevent \
		harfbuzz>=10.1.0:print/harfbuzz \
		graphite2>=1.3.14:graphics/graphite2 \
		png>=1.6.45:graphics/png \
		dav1d>=1.0.0:multimedia/dav1d \
		libvpx>=1.15.0:multimedia/libvpx \
		${PYTHON_PKGNAMEPREFIX}sqlite3>0:databases/py-sqlite3@${PY_FLAVOR} \
		v4l_compat>0:multimedia/v4l_compat \
		nasm:devel/nasm \
		yasm:devel/yasm \
		zip:archivers/zip

USES=		tar:xz
USE_GECKO=	gecko
USE_GITHUB=	nodefault
USE_GITLAB=	nodefault
USE_MOZILLA=	-sqlite
CPE_VENDOR=	mullvad
CPE_PRODUCT=	mullvad_browser

GECKO_TAG=	153.9.0esr-16.0-1-build2
GH_TUPLE=	mozilla-l10n:firefox-l10n:7098ff573b1c7bd1983e7fbb8ac33f18717a923f:l10n
GL_TUPLE=	https://gitlab.torproject.org:tpo:translation:4c39222497665d8cd25524a7339a8ac6e45a6161:base \
		https://gitlab.torproject.org:tpo:translation:ce0d5f70fb363771eaa7b8c7eae3182cdea0b318:mullvad

WRKSRC=		${WRKDIR}/firefox-mullvad-browser-${GECKO_TAG}

SUB_FILES=	${PORTNAME}.desktop ${PORTNAME}.sh

LOCALES=	ar da de es-ES fa fi fr it ja ko my nb-NO nl pl pt-BR ru \
		sv-SE th tr zh-CN zh-TW
L10N_DIR=	${WRKDIR}/.mozbuild/l10n-central

MAKE_ENV+=	MOZ_CHROME_MULTILOCALE="${LOCALES}"

MOZ_EXPORT=	MOZILLA_OFFICIAL="1" \
		MOZ_APP_BASENAME="MullvadBrowser" \
		MOZ_APP_DISPLAYNAME="Mullvad Browser" \
		MOZ_APP_NAME="${PORTNAME}" \
		MOZ_TELEMETRY_REPORTING=""
MOZ_OPTIONS=	--enable-application=browser \
		--disable-backgroundtasks \
		--disable-crashreporter \
		--disable-legacy-profile-creation \
		--disable-parental-controls \
		--disable-proxy-direct-failover \
		--disable-system-policies \
		--disable-system-preferences \
		--enable-bundled-fonts \
		--enable-proxy-bypass-protection \
		--with-base-browser-version=${DISTVERSION} \
		--with-branding=browser/branding/mb-release \
		--with-distribution-id=net.mullvad \
		--with-user-appdir=Mullvad

.include "${.CURDIR}/../../www/firefox/Makefile.options"

.include <bsd.port.options.mk>

.if ${ARCH} != powerpc64
BUILD_DEPENDS+=	${LOCALBASE}/share/wasi-sysroot/lib/wasm32-wasip1/libc++abi.a:devel/wasi-libcxx${LLVM_VERSION} \
		${LOCALBASE}/share/wasi-sysroot/lib/wasm32-wasip1/libc.a:devel/wasi-libc@${LLVM_VERSION} \
		wasi-compiler-rt${LLVM_VERSION}>0:devel/wasi-compiler-rt${LLVM_VERSION}
MOZ_OPTIONS+=	--with-wasi-sysroot=${LOCALBASE}/share/wasi-sysroot
.else
MOZ_OPTIONS+=	--without-wasm-sandboxed-libraries
.endif

post-patch:
	@${REINPLACE_CMD} -e '/MOZ_GOOGLE_/d' ${WRKSRC}/.mozconfig
	@${REINPLACE_CMD} -e 's|<dir prefix="cwd">fonts</dir>|<dir>${PREFIX}/lib/${PORTNAME}/fonts</dir>|' \
		${WRKDIR}/${PORTNAME}/Browser/fonts/fonts.conf

post-configure:
	@${MKDIR} ${L10N_DIR}
.for l in ${LOCALES}
	@${CP} -R ${WRKSRC_l10n}/${l} ${L10N_DIR}/
	@${CP} ${WRKSRC_base}/${l}/base-browser.ftl ${L10N_DIR}/${l}/toolkit/toolkit/global/
	@${CP} -R ${WRKSRC_mullvad}/${l} ${L10N_DIR}/
.endfor

post-build:
	cd ${WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		MOZBUILD_STATE_PATH=${WRKDIR}/.mozbuild AB_CD=multi MOZ_AUTOMATION=1 \
		./mach package-multi-locale --locales en-US ${LOCALES}

post-install:
	@${RM} ${STAGEDIR}${PREFIX}/bin/${PORTNAME}
	${INSTALL_SCRIPT} ${WRKDIR}/${PORTNAME}.sh ${STAGEDIR}${PREFIX}/bin/${PORTNAME}
	${INSTALL_DATA} ${WRKDIR}/${PORTNAME}.desktop ${STAGEDIR}${DESKTOPDIR}
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/pixmaps \
		${STAGEDIR}${PREFIX}/lib/${PORTNAME}/distribution/extensions \
		${STAGEDIR}${PREFIX}/lib/${PORTNAME}/fonts
	${RLN} ${STAGEDIR}${PREFIX}/lib/${PORTNAME}/browser/chrome/icons/default/default128.png \
		${STAGEDIR}${PREFIX}/share/pixmaps/${PORTNAME}.png
	${INSTALL_DATA} ${WRKDIR}/${PORTNAME}/Browser/fonts/*.[ot]tf \
		${WRKDIR}/${PORTNAME}/Browser/fonts/fonts.conf \
		${STAGEDIR}${PREFIX}/lib/${PORTNAME}/fonts
	${INSTALL_DATA} ${WRKDIR}/${PORTNAME}/Browser/distribution/extensions/*.xpi \
		${STAGEDIR}${PREFIX}/lib/${PORTNAME}/distribution/extensions

.include <bsd.port.mk>
