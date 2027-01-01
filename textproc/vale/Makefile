PORTNAME=	vale
DISTVERSIONPREFIX=	v
DISTVERSION=	3.33.2
PORTREVISION=	1
CATEGORIES=	textproc

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Command-line tool that brings editorial style guide to life
WWW=		https://vale.sh/

LICENSE=	LicenseRef-SCOWL-Atkinson MIT
LICENSE_COMB=	multi
LICENSE_NAME_LicenseRef-SCOWL-Atkinson=	SCOWL (Spell Checker Oriented Word Lists) License
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE
LICENSE_FILE_LicenseRef-SCOWL-Atkinson=	${FILESDIR}/LICENSE.SCOWL
LICENSE_PERMS_LicenseRef-SCOWL-Atkinson=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

NOT_FOR_ARCHS=		armv6 armv7 i386 powerpc
NOT_FOR_ARCHS_REASON=	integer constants overflow on 32-bit; upstream only supports 64-bit

USES=		go:modules
GO_MODULE=	github.com/errata-ai/${PORTNAME}/v3
GO_TARGET=	./cmd/vale

PLIST_FILES=	bin/vale

do-build:
	(cd ${GO_WRKSRC}; \
	for t in ${GO_TARGET}; do \
		out=$$(${BASENAME} $$(${ECHO_CMD} $${t} | \
			${SED} -Ee 's/^[^:]*:([^:]+).*$$/\1/' -e 's/^\.$$/${PORTNAME}/')); \
		pkg=$$(${ECHO_CMD} $${t} | \
			${SED} -Ee 's/^([^:]*).*$$/\1/' -e 's/^${PORTNAME}$$/./'); \
		${ECHO_MSG} "===>  Building $${out} from $${pkg}"; \
		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${GO_ENV} GOMAXPROCS=${MAKE_JOBS_NUMBER} GOPROXY=off ${GO_CMD} build \
			-ldflags="-s -w -X main.Version=${DISTVERSION}" -mod=mod -buildmode=exe -v -trimpath -buildvcs=false \
			-o ${GO_WRKDIR_BIN}/$${out} \
			$${pkg}; \
	done)

.include <bsd.port.mk>
