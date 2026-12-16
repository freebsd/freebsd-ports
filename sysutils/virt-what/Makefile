PORTNAME=	virt-what
PORTVERSION=	1.27
CATEGORIES=	sysutils
MASTER_SITES=	https://people.redhat.com/~rjones/virt-what/files/

MAINTAINER=	otis@FreeBSD.org
COMMENT=	Utility to determine whether it is being run in virtual environment
WWW=		https://people.redhat.com/~rjones/virt-what/

LICENSE=	GPL-2.0-only

USES=		gmake perl5

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share

PLIST_FILES=	libexec/virt-what-cpuid-helper \
		sbin/virt-what \
		sbin/virt-what-cvm \
		share/man/man1/virt-what-cvm.1.gz \
		share/man/man1/virt-what.1.gz

.include <bsd.port.mk>
