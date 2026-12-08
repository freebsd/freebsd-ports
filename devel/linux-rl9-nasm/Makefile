PORTNAME=	nasm
PORTVERSION=	2.15.03
DISTVERSIONSUFFIX=	-7.el9
CATEGORIES=	devel

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Portable x86 assembler which uses Intel-like syntax
WWW=		https://www.nasm.us/

LICENSE=	BSD3CLAUSE

USES=		cpe linux:rl9
USE_LINUX_RPM=	nolib
CPE_VENDOR=	nasm
CPE_PRODUCT=	netwide_assembler
CPE_TARGET_SW=	linux

DOCSDIR=	${PREFIX}/usr/share/doc/${PORTNAME}${PKGNAMESUFFIX}

OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
