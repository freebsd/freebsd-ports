PORTNAME=	afterglow
DISTVERSION=	1.6.2
PORTREVISION=	3
CATEGORIES=	security graphics net-mgmt
MASTER_SITES=	SF/${PORTNAME}/AfterGlow%201.x/${PORTVERSION}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Collection of graph-generating scripts
WWW=		https://sourceforge.net/projects/afterglow/

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/GPL

DEPRECATED=	Broken with Perl 5.22+ (defined(@array) is fatal), upstream inactive since 2015
EXPIRATION_DATE=2027-01-31

RUN_DEPENDS=	dot:graphics/graphviz \
		p5-Text-CSV>=0:textproc/p5-Text-CSV \
		p5-Crypt-Rijndael>=0:security/p5-Crypt-Rijndael \
		p5-IP-Anonymous>=0:net/p5-IP-Anonymous

USES=		shebangfix
USE_LDCONFIG=	yes

SHEBANG_FILES=	data/generate.pl \
		src/perl/charts/*.pl \
		src/perl/graph/afterglow.pl \
		src/perl/loganalysis/*.pl \
		src/perl/loganalysis/*.sh \
		src/perl/parsers/*.pl

NO_ARCH=	yes
NO_BUILD=	yes
PORTSCOUT=	skipv:2.0

WRKSRC=		${WRKDIR}/${PORTNAME}

do-install:
	${MKDIR} ${STAGEDIR}${DATADIR}/data
	${MKDIR} ${STAGEDIR}${DATADIR}/charts
	${MKDIR} ${STAGEDIR}${DATADIR}/graph
	${MKDIR} ${STAGEDIR}${DATADIR}/loganalysis
	${MKDIR} ${STAGEDIR}${DATADIR}/parsers
	(cd ${WRKSRC}/data/ && ${COPYTREE_SHARE} \* ${STAGEDIR}${DATADIR}/data "! -name generate.pl")
	(cd ${WRKSRC}/data/ && ${COPYTREE_BIN} \* ${STAGEDIR}${DATADIR}/data "-name generate.pl")
	(cd ${WRKSRC}/src/perl/charts/ && ${COPYTREE_SHARE} \* ${STAGEDIR}${DATADIR}/charts "! -name *\.pl")
	(cd ${WRKSRC}/src/perl/charts/ && ${COPYTREE_BIN} \* ${STAGEDIR}${DATADIR}/charts "-name *\.pl")
	(cd ${WRKSRC}/src/perl/graph/ && ${COPYTREE_SHARE} \* ${STAGEDIR}${DATADIR}/graph "! -name *\.pl")
	(cd ${WRKSRC}/src/perl/graph/ && ${COPYTREE_BIN} \* ${STAGEDIR}${DATADIR}/graph "-name *\.pl")
	(cd ${WRKSRC}/src/perl/loganalysis/ && ${COPYTREE_SHARE} \* ${STAGEDIR}${DATADIR}/loganalysis "! ( -name *\.pl -or -name *\.sh )")
	(cd ${WRKSRC}/src/perl/loganalysis/ && ${COPYTREE_BIN} \* ${STAGEDIR}${DATADIR}/loganalysis "( -name *\.pl -or -name *\.sh )")
	(cd ${WRKSRC}/src/perl/parsers/ && ${COPYTREE_SHARE} \* ${STAGEDIR}${DATADIR}/parsers "! -name *\.pl")
	(cd ${WRKSRC}/src/perl/parsers/ && ${COPYTREE_BIN} \* ${STAGEDIR}${DATADIR}/parsers "-name *\.pl")

.include <bsd.port.mk>
