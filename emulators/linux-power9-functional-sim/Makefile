PORTNAME=	power9-functional-sim
PORTVERSION=	1.1
DISTVERSIONSUFFIX=	-0.f22
PORTREVISION=	2
CATEGORIES=	emulators linux
MASTER_SITES=	https://public.dhe.ibm.com/software/server/powerfuncsim/p9/packages/v1.1-0/
DISTFILES_amd64=	systemsim-p9-${DISTVERSIONFULL}${EXTRACT_SUFX_amd64}
SRC_DISTFILES=

MAINTAINER=	kbowling@FreeBSD.org
COMMENT=	IBM POWER9 Functional Simulator (mambo) (Rocky Linux ${LINUX_DIST_VER})
WWW=		https://www.ibm.com/support/pages/ibm-power9-functional-simulator-overview

LICENSE=	IBMFUNCTIONALSIM
LICENSE_NAME=	IBM Functional Simulator License
LICENSE_FILE=	${WRKSRC}/opt/ibm/systemsim-p9/license/Softcopy/LA_en
LICENSE_PERMS=	dist-mirror pkg-mirror auto-accept

ONLY_FOR_ARCHS=	amd64

RUN_DEPENDS=	bash:shells/bash

USES=		linux:rl9 perl5 shebangfix
SHEBANG_FILES=	opt/ibm/systemsim-p9/bin/systemsim
SHEBANG_GLOB=	*.sh *.pl
USE_LDCONFIG=	yes
USE_LINUX=	tcl86
USE_LINUX_RPM=	nolib
USE_PERL5=	run

.include <bsd.port.mk>
