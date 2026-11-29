PORTNAME=	easy-profiler
DISTVERSIONPREFIX=	v
DISTVERSION=	2.1.0-41
DISTVERSIONSUFFIX=	-g3104dd4
PORTREVISION=	1
CATEGORIES=	devel

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Lightweight profiler library for C++
WWW=		https://github.com/yse/easy_profiler

LICENSE=	Apache-2.0 MIT
LICENSE_COMB=	dual
LICENSE_FILE_APACHE20=	${WRKSRC}/easy_profiler_core/LICENSE.APACHE
LICENSE_FILE_MIT=	${WRKSRC}/easy_profiler_core/LICENSE.MIT

BROKEN_i386=	see https://github.com/yse/easy_profiler/issues/202

USES=		cmake compiler:c++17-lang qt:6
USE_QT=		base

USE_GITHUB=	yes
GH_ACCOUNT=	yse
GH_PROJECT=	easy_profiler
GH_TAGNAME=	3e9a3d70e4378479da3166dbfb6639ac95c71356

CXXFLAGS+=	-Dint64=int64_t

post-install:
	@${RM} ${STAGEDIR}${PREFIX}/LICENSE.*

.include <bsd.port.mk>
