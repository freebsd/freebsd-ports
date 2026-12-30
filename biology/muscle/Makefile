PORTNAME=	muscle
PORTVERSION=	5.3
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	biology

MAINTAINER=	rodrigo@FreeBSD.org
COMMENT=	MUltiple Sequence Comparison by Log-Expectation
WWW=		https://www.drive5.com/muscle/

LICENSE=	GPLv3

USES=		gmake
USE_GITHUB=	yes
GH_ACCOUNT=	rcedgar
ALL_TARGET=
WRKSRC_SUBDIR=	src

PLIST_FILES=	bin/muscle

post-patch:
	echo '"2cf9d33"' > ${WRKSRC}/gitver.txt

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/../bin/muscle ${STAGEDIR}${PREFIX}/bin/

.include <bsd.port.mk>
