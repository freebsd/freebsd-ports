PORTNAME=	formats
PORTVERSION=	${TEXLIVE_VERSION}
CATEGORIES=	print
MASTER_SITES=	#empty
PKGNAMEPREFIX=	tex-
DISTFILES=	#empty
EXTRACT_ONLY=	#empty

MAINTAINER=	tex@FreeBSD.org
COMMENT=	Formats for basic TeX engines and the 'latex' command
WWW=		https://tug.org/texlive/

USES=		cpe tex
USE_TEX=	base basic fmtutil texhash texmf web2c
CPE_VENDOR=	tug
CPE_PRODUCT=	texlive
CPE_VERSION=	${TEXLIVE_YEAR}

NO_ARCH=	yes
NO_BUILD=	yes
NO_INSTALL=	yes

TEXHASHDIRS=	${TEXMFVARDIR}
TEX_FORMATS=	amstex csplain eplain latex-bin metafont mex mptopdf \
		pdftex tex

.include <bsd.port.mk>
