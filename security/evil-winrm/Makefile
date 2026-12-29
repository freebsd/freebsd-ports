PORTNAME=	evil-winrm
PORTVERSION=	4.1
CATEGORIES=	security rubygems
MASTER_SITES=	RG
PKGNAMEPREFIX=

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	WinRM shell for penetration testing
WWW=		https://github.com/Hackplayers/evil-winrm

LICENSE=	LGPL3
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-benchmark>=0.1.0:benchmarks/rubygem-benchmark \
		rubygem-csv>=2.4.8:devel/rubygem-csv \
		rubygem-fileutils>=1.0<2:devel/rubygem-fileutils \
		rubygem-logger>=1.4.3<2:devel/rubygem-logger \
		rubygem-readline>=0.0.4<0.1:devel/rubygem-readline \
		rubygem-readline-ext>=0.2.0<0.3:devel/rubygem-readline-ext \
		rubygem-stringio>=3.0<4:devel/rubygem-stringio \
		rubygem-syslog>=0.3.0:devel/rubygem-syslog \
		rubygem-winrm>=2.3.7<3:sysutils/rubygem-winrm \
		rubygem-winrm-fs>=1.3.2<2:filesystems/rubygem-winrm-fs

USES=		gem

NO_ARCH=	yes

PLIST_FILES=	bin/evil-winrm

.include <bsd.port.options.mk>

.if ${OPSYS} == FreeBSD && ${OSVERSION} < 1500000
RUN_DEPENDS+=	${LOCALBASE}/lib/libgssapi_krb5.so.2:security/krb5
.endif

.include <bsd.port.mk>
