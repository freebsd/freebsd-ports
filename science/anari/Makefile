PORTNAME=	ANARI
DISTVERSIONPREFIX=	v
DISTVERSION=	0.17.1
CATEGORIES=	science devel graphics
PKGNAMESUFFIX=	-SDK

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	ANARI Cross-Platform 3D Rendering Engine API
WWW=		https://www.khronos.org/anari/

LICENSE=	Apache-2.0

USES=		cmake:testing python

USE_GITHUB=	yes
GH_ACCOUNT=	KhronosGroup
GH_PROJECT=	${PORTNAME}${PKGNAMESUFFIX}

DATADIR=	${PREFIX}/share/${PORTNAME:tl}
PLIST_SUB=	VER=${PORTVERSION}
USE_LDCONFIG=	yes

TEST_ENV=	ANARI_LIBRARY=helide

OPTIONS_DEFINE=	DOCS EXAMPLES

EXAMPLES_CMAKE_BOOL=	BUILD_EXAMPLES

PORTDOCS=	*
PORTEXAMPLES=	*

.include <bsd.port.pre.mk>

.if ${ARCH} == i386 && ${OSREL:R} == 14
BROKEN=		unsupported (Unknown ISA)
.endif

.if ${ARCH:Mpowerpc64*}
# embree, used by the helide example device, has no PowerPC support
CMAKE_ARGS+=	-DBUILD_HELIDE_DEVICE=OFF
PLIST_SUB+=	HELIDE="@comment "
.else
LIB_DEPENDS+=	libembree4.so:graphics/embree \
		libtbb.so:devel/onetbb
PLIST_SUB+=	HELIDE=""
.endif

.include <bsd.port.post.mk>
