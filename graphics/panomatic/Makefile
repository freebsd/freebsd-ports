PORTNAME=	panomatic
PORTVERSION=	0.9.4
PORTREVISION=	14
CATEGORIES=	graphics
MASTER_SITES=	SF
DISTNAME=	${PORTNAME}-${PORTVERSION}-src

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

MAINTAINER=	ii@any.com.ru
COMMENT=	Tool that automates the creation of control points
WWW=		http://aorlinsk2.free.fr/panomatic/

BUILD_DEPENDS=	bjam:devel/boost-jam \
		${LOCALBASE}/include/boost/format.hpp:devel/boost-libs

USES=		dos2unix gmake tar:bzip2
USE_CXXSTD=	c++14

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--with-boost=${LOCALBASE}/include

WRKSRC=		${WRKDIR}/${PORTNAME}-${PORTVERSION}

PLIST_FILES=	bin/panomatic

.include <bsd.port.mk>
