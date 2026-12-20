PORTNAME=	spack
DISTVERSION=	1.2.3
CATEGORIES=	devel
MASTER_SITES=	https://github.com/${PORTNAME}/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	rikka.goering@outlook.de
COMMENT=	Flexible package manager for HPC
WWW=		https://spack.io/

LICENSE=	APACHE20 MIT
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE-APACHE

RUN_DEPENDS=	bash:shells/bash \
		git:devel/git \
		rsync:net/rsync

USES=		python:run shebangfix

SHEBANG_FILES=	bin/sbang bin/spack bin/spack-python bin/spack-tmpconfig
SHEBANG_GLOB=	*.bash *.py *.sh

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	${PORTNAME}.sh

do-install:
	${INSTALL_SCRIPT} ${WRKDIR}/${PORTNAME}.sh ${STAGEDIR}/${PREFIX}/bin/${PORTNAME}
	@${MKDIR} ${STAGEDIR}${DATADIR}/bin ${STAGEDIR}${ETCDIR}
# Preserve upstream runtime tree under one private root
	${INSTALL_SCRIPT} ${SHEBANG_FILES:S|^|${WRKSRC}/|} ${STAGEDIR}${DATADIR}/bin
	(cd ${WRKSRC} && ${COPYTREE_SHARE} "etc lib share var" ${STAGEDIR}${DATADIR})
# Seed site config separately for admins
	(cd ${WRKSRC}/etc/spack/site && ${COPYTREE_SHARE} . ${STAGEDIR}${ETCDIR})

.include <bsd.port.mk>
