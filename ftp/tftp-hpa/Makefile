PORTNAME=	tftp-hpa
PORTVERSION=	5.2
PORTREVISION=	3
CATEGORIES=	ftp
MASTER_SITES=	KERNEL_ORG/software/network/tftp/tftp-hpa

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Advanced TFTP server

LICENSE=	BSD4CLAUSE

USES=		cpe gmake tar:xz
CPE_VENDOR=	tftp-hpa_project
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
USE_RC_SUBR=	tftpd

OPTIONS_DEFINE=	DOCS

DESTDIRNAME=	INSTALLROOT

PLIST_FILES=	bin/tftp \
		libexec/in.tftpd \
		share/man/man1/tftp.1.gz \
		share/man/man8/in.tftpd.8.gz \
		share/man/man8/tftpd.8.gz
PORTDOCS=	CHANGES \
		README \
		README.security

post-patch:
	@${REINPLACE_CMD} -e 's,SBINDIR,LIBEXECDIR,; s,sbindir,libexecdir,' \
	    ${WRKSRC}/MCONFIG.in
	@${REINPLACE_CMD} -e 's,SBINDIR,LIBEXECDIR,g' \
	    ${WRKSRC}/tftpd/Makefile

post-install:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
.for docfile in ${PORTDOCS}
	${INSTALL_DATA} ${WRKSRC}/${docfile} ${STAGEDIR}${DOCSDIR}
.endfor

.include <bsd.port.mk>
