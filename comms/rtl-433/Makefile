PORTNAME=	rtl-433
PORTVERSION=	25.12
PORTREVISION=	2
CATEGORIES=	comms hamradio

MAINTAINER=	rodrigo@FreeBSD.org
COMMENT=	Generic RF data receiver and decoder for ISM band devices
WWW=		https://github.com/merbanan/rtl_433

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	librtlsdr.so:comms/rtl-sdr \
		libSoapySDR.so:misc/soapysdr

USES=		cmake cpe pkgconfig ssl

CPE_PRODUCT=	rtl_433
CPE_VENDOR=	rtl_433_project

USE_GITHUB=	yes
GH_ACCOUNT=	merbanan
GH_PROJECT=	rtl_433
USE_RC_SUBR=	rtl_433

post-install:
	${INSTALL} ${WRKSRC}/conf/rtl_433.example.conf ${STAGEDIR}${PREFIX}/etc/rtl_433.conf

.include <bsd.port.mk>
