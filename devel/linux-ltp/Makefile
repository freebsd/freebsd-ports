# Note that this port uses RPMs from openSUSE - CentOS doesn't seem
# to carry LTP packages.  For future updates, here's the openSUSE
# package site: https://build.opensuse.org/package/show/benchmark/ltp

PORTNAME=	ltp
PORTVERSION=	20200605
DISTVERSIONSUFFIX=	.b54247721-368.1
PORTREVISION=	1
CATEGORIES=	devel
MASTER_SITES=	LOCAL/trasz:DEFAULT,amd64,SOURCE

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Linux Test Project (SUSE Linux Enterprise 15)
WWW=		https://github.com/linux-test-project/ltp

LICENSE=	GPLv2+

DEPRECATED=		Requires Linux packages that are only available for CentOS 7 (EOL since June 2024)
EXPIRATION_DATE=	2027-01-31

ONLY_FOR_ARCHS=	amd64

USES=		linux:c7
USE_LINUX=	dosfstools libaio numactl-libs
USE_LINUX_RPM=	yes

.include <bsd.port.mk>
