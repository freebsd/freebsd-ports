PORTNAME=	nessus
DISTVERSION=	10.12.7
CATEGORIES=	security linux
MASTER_SITES=	https://www.tenable.com/downloads/api/v2/pages/nessus/files/
PKGNAMEPREFIX=	linux-
DISTNAME=	Nessus-${DISTVERSION}-el9.x86_64
EXTRACT_SUFX=	.rpm
EXTRACT_ONLY=

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Vulnerability scanner by Tenable
WWW=		https://www.tenable.com/products/nessus

LICENSE=	TENABLE
LICENSE_NAME=	Tenable Master Agreement
LICENSE_TEXT=	Use requires acceptance of the Tenable Master Agreement and an \
		activation code. Redistribution is not permitted, see \
		https://static.tenable.com/prod_docs/tenable_slas.html
LICENSE_PERMS=	no-dist-mirror no-dist-sell no-pkg-mirror no-pkg-sell no-auto-accept

ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	only amd64 binaries are provided by the vendor

USES=		cpe linux:rl9
CPE_VENDOR=	tenable
USE_RC_SUBR=	nessusd

NO_BUILD=	yes
SUB_FILES=	pkg-message
SUB_LIST=	NESSUSDIR=${LINUXBASE}/opt/nessus
NO_WRKSUBDIR=	yes
PLIST_SUB=	LINUXBASE=${LINUXBASE}

do-install:
	@${MKDIR} ${STAGEDIR}${LINUXBASE}
	${TAR} -xf ${DISTDIR}/${DISTNAME}${EXTRACT_SUFX} \
		-C ${STAGEDIR}${LINUXBASE} \
		--exclude ./opt/nessus/etc/nessus/fipsmodule.cnf ./opt

.include <bsd.port.mk>
