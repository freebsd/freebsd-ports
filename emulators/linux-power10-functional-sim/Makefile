PORTNAME=	power10-functional-sim
DISTVERSION=	1.2-4
CATEGORIES=	emulators linux
MASTER_SITES=	https://public.dhe.ibm.com/software/server/powerfuncsim/p10/packages/v${DISTVERSION}/rhel8/
DISTFILES_amd64=	systemsim-p10-${DISTVERSION}${EXTRACT_SUFX_amd64}
SRC_DISTFILES=

MAINTAINER=	kbowling@FreeBSD.org
COMMENT=	IBM POWER10 Functional Simulator (mambo) (Rocky Linux ${LINUX_DIST_VER})
WWW=		https://www.ibm.com/support/pages/node/6491145

LICENSE=	IBMFUNCTIONALSIM
LICENSE_NAME=	IBM Functional Simulator License
LICENSE_FILE=	${FILESDIR}/LA_en.txt
LICENSE_PERMS=	dist-mirror pkg-mirror auto-accept

ONLY_FOR_ARCHS=	amd64

RUN_DEPENDS=	bash:shells/bash

USES=		linux:rl9 perl5 shebangfix
SHEBANG_FILES=	opt/ibm/systemsim-p10-${DISTVERSION}/bin/systemsim
SHEBANG_GLOB=	*.sh *.pl
USE_LDCONFIG=	yes
USE_LINUX=	tcl86
USE_LINUX_RPM=	nolib
USE_PERL5=	run

PLIST_SUB=	DISTVERSION=${DISTVERSION}

post-install:
# The RPM only uses usr for build ID links, which linux.mk skips.
	${RMDIR} ${STAGEDIR}${PREFIX}/usr

.include <bsd.port.mk>
