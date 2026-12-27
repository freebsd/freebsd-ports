PORTNAME=	minizinc
DISTVERSION=	2.11.1
CATEGORIES=	math lang

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Constraint modeling language
WWW=		https://www.minizinc.org/ \
		https://github.com/MiniZinc

LICENSE=	MPL20
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

LIB_DEPENDS=	libCbc.so:math/cbc \
		libCgl.so:math/cgl \
		libchuffed_fzn.so:math/chuffed \
		libCoinUtils.so:math/coinutils \
		libgecodekernel.so:math/gecode \
		libgmp.so:math/gmp \
		libmpfr.so:math/mpfr \
		libOsi.so:math/osi \
		libOsiClp.so:math/clp

USES=		bison cmake compiler:c++17-lang gl qt:6
USE_GL=		gl
USE_LDCONFIG=	yes
USE_QT=		base

USE_GITHUB=	yes
GH_ACCOUNT=	MiniZinc
GH_PROJECT=	libminizinc
GH_TUPLE=	Dekker1:tree-feller:v0.1.1:tree_feller/_deps/tree_feller-src \
		microsoft:mimalloc:v3.5.3:mimalloc/_deps/mimalloc-src \
		tree-sitter:tree-sitter:v0.26.12:tree_sitter/_deps/tree-sitter-src

CMAKE_ON=	BUILD_SHARED_LIBS

CXXFLAGS+=	-DFREEBSD_MZN_STDLIB_DIR="\\\"${DATADIR}\\\""
CXXFLAGS+=	-I${LOCALBASE}/include/highs # workaround for https://github.com/MiniZinc/libminizinc/issues/744
LDFLAGS+=	-L${LOCALBASE}/lib # workaround for https://github.com/MiniZinc/libminizinc/issues/744

CONFLICTS_BUILD=	CoinMP

.include <bsd.port.mk>
