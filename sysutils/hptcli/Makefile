PORTNAME=	hptcli
DISTVERSION=	3.6
PORTREVISION=	3
CATEGORIES=	sysutils
MASTER_SITES=	https://download.freenas.org/distfiles/
DISTNAME=	CLI-FreeBSD-3.6-1-120913
EXTRACT_SUFX=	.tgz

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	HighPoint storage controllers management CLI
WWW=		http://www.highpoint-tech.com/USA_new/cs-service_support.htm

# Converted from RESTRICTED
LICENSE=	hptcli
LICENSE_NAME=	hptcli
LICENSE_TEXT=	Redistribution is not allowed
LICENSE_PERMS=	auto-accept

DEPRECATED=	Closed-source static binaries with embedded OpenSSL 0.9.8k (2009), cannot be patched
EXPIRATION_DATE=	2027-01-29

ONLY_FOR_ARCHS=	i386 amd64

NO_BUILD=	yes

NO_WRKSUBDIR=	yes

post-extract:
	cd ${WRKSRC} && ${TAR} -xf hptraidconf-3.6-1.tbz && \
		${TAR} -xf hptsvr-3.6-1.tbz

.include <bsd.port.pre.mk>

do-install:
	${INSTALL_MAN} ${WRKSRC}/hptraidconf.1 ${STAGEDIR}${PREFIX}/share/man/man1
.if ${ARCH} == "i386"
	${INSTALL_PROGRAM} ${WRKSRC}/hptraidconf-8.0 ${STAGEDIR}${PREFIX}/bin/hptraidconf
	${INSTALL_PROGRAM} ${WRKSRC}/hptsvr-3.6/hptsvr-8.0 ${STAGEDIR}${PREFIX}/sbin/hptsvr
.else
	${INSTALL_PROGRAM} ${WRKSRC}/hptraidconf-8.0.amd64 ${STAGEDIR}${PREFIX}/bin/hptraidconf
	${INSTALL_PROGRAM} ${WRKSRC}/hptsvr-3.6/hptsvr-8.0.amd64 ${STAGEDIR}${PREFIX}/sbin/hptsvr
.endif

.include <bsd.port.post.mk>
