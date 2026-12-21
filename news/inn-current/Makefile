PORTNAME=	inn-current
PORTVERSION=	${SNAPSHOT}
PORTREVISION=	0
MASTER_SITES=	https://github.com/InterNetNews/inn/releases/download/nightly/
DISTNAME=	inn-CURRENT-${SNAPSHOT}

BRANCH=		2.8
SNAPSHOT=	20261221

CONFLICTS=	inn-2.[0-9]*

CPE_PRODUCT=	inn

INNLIB_LONG=		9.1.0
LIBVER_LONG=		3.0.10
LIBSTORAGEVER_LONG=	5.0.0

SASL_DESC=	Enable SASL authentication in nnrpd

MASTERDIR=	${.CURDIR}/../inn
PKGDIR=		${.CURDIR}
DISTINFO_FILE=	${.CURDIR}/distinfo

.include "${MASTERDIR}/Makefile"
