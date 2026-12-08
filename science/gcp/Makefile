PORTNAME=	gcp
DISTVERSIONPREFIX=	v
DISTVERSION=	2.4.0
CATEGORIES=	science # chemistry

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Geometrical Counter-Poise Correction
WWW=		https://github.com/grimme-lab/gcp

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	asciidoctor:textproc/rubygem-asciidoctor
LIB_DEPENDS=	libmctc-lib.so:science/mctc-lib \
		libs-dftd3.so:science/simple-dftd3

USES=		fortran meson pkgconfig
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	grimme-lab
GH_TUPLE=	grimme-lab:mctc-lib:v0.2.0:mctc_lib/subprojects/mctc-lib \
		grimme-lab:mstore:v0.1.1:mstore/subprojects/mstore

PLIST_FILES=	bin/mctc-gcp \
		lib/libmctc-gcp.a \
		lib/libmctc-gcp.so \
		lib/libmctc-gcp.so.${DISTVERSION:R:R} \
		lib/libmctc-gcp.so.${DISTVERSION} \
		libdata/pkgconfig/mctc-gcp.pc \
		share/man/man1/mctc-gcp.1.gz

# tests as of 2.4.0: Ok: 23  Fail: 0

.include <bsd.port.mk>
