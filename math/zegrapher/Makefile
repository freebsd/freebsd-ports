PORTNAME=	ZeGrapher
DISTVERSIONPREFIX=	v
DISTVERSION=	4.0.0
CATEGORIES=	math graphics

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Software for plotting mathematical objects
WWW=		https://zegrapher.com/en/ \
		https://github.com/AdelKS/ZeGrapher

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${LOCALBASE}/include/boost/math/special_functions/binomial.hpp:devel/boost-libs

USES=		cmake:indirect compiler:c++23-lang desktop-file-utils gl localbase meson pkgconfig qt:6 shared-mime-info
USE_QT=		base declarative shadertools svg tools:build
USE_GL=		gl

USE_GITHUB=	yes
GH_ACCOUNT=	AdelKS
GH_TUPLE=	AdelKS:ZeCalculator:v0.13.6:ZeCalculator/subprojects/zecalculator \
		stephenberry:glaze:v9.0.0:glaze/subprojects/glaze

PORTSCOUT=	limit:^[1-9].*

MESON_ARGS=	-Dtest=true
TEST_ENV=	QT_QPA_PLATFORM=offscreen

post-patch:
	${CP} ${WRKSRC}/subprojects/packagefiles/glaze/meson.build ${WRKSRC}/subprojects/glaze/
	${CP} ${WRKSRC}/subprojects/packagefiles/glaze/version.sh ${WRKSRC}/subprojects/glaze/

post-install:
	${RM} ${STAGEDIR}${PREFIX}/libdata/pkgconfig/zecalculator.pc

# tests are enabled with MESON_ARGS=-Dtest=true
# tests as of 4.0.0: Ok: 18, Fail: 0, Skipped: 1

.include <bsd.port.mk>
