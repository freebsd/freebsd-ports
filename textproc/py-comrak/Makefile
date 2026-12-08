PORTNAME=	comrak
PORTVERSION=	0.0.16
PORTREVISION=	3
CATEGORIES=	textproc python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	comrak-${PORTVERSION}${EXTRACT_SUFX}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Python bindings for the Comrak Rust library, a fast CommonMark/GFM parser
WWW=		https://github.com/lmmx/comrak

LICENSE=	MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.13<2.0:devel/py-maturin@${PY_FLAVOR}

USES=		cargo cpe python
USE_PYTHON=	autoplist concurrent pep517
CPE_VENDOR=	comrak_project
CPE_TARGET_SW=	rust
CPE_VERSION=	${CARGO_CRATES:Mcomrak-[0-9]*:C/^comrak-//}

CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no

.include <bsd.port.mk>
