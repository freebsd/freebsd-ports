PORTNAME=	mod_auth_kerb
DISTVERSION=	5.4
PORTREVISION=	10
CATEGORIES=	www
MASTER_SITES=	SF/modauthkerb/${PORTNAME}/${PORTNAME}-${PORTVERSION}
PKGNAMEPREFIX=	${APACHE_PKGNAMEPREFIX}
PKGNAMESUFFIX=	2

MAINTAINER=	apache@FreeBSD.org
COMMENT=	Apache module for authenticating users with Kerberos v5
WWW=		https://modauthkerb.sourceforge.net/

DEPRECATED=	Does not load on FreeBSD 15 by default, use www/mod_auth_gssapi
EXPIRATION_DATE=	2027-01-31

LICENSE=	MIT BSD3CLAUSE
LICENSE_COMB=	multi
LICENSE_FILE_BSD3CLAUSE=	${WRKSRC}/LICENSE
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE

USES=		apache

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	-with-krb5=${GSSAPIBASEDIR} --without-krb4

PORTSCOUT=	limit:^5.4

OPTIONS_DEFAULT=	GSSAPI_BASE
OPTIONS_SINGLE=		GSSAPI
OPTIONS_SINGLE_GSSAPI=	GSSAPI_BASE GSSAPI_HEIMDAL GSSAPI_MIT

GSSAPI_BASE_DESC=	Use Base version of GSS API
GSSAPI_DESC=		Use Base version of GSS API
GSSAPI_HEIMDAL_DESC=	Use Heimdal implementation of GSS API
GSSAPI_MIT_DESC=	Use MIT implementation of GSS API

GSSAPI_BASE_USES=	gssapi
GSSAPI_HEIMDAL_USES=	gssapi:heimdal
GSSAPI_HEIMDAL_EXTRA_PATCHES=	${PATCHDIR}/extra-patch-src__mod_auth_kerb.c
GSSAPI_MIT_USES=	gssapi:mit
GSSAPI_MIT_BROKEN=	Does not load, krb5_rc_dfl_* are no longer exported by MIT Kerberos

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MGSSAPI_BASE} && ${OSVERSION} >= 1501000
BROKEN=		Does not load, krb5_rc_dfl_* are no longer exported by base Kerberos
.endif

.include <bsd.port.mk>
