PORTNAME=	stalwart-proxy
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.0
PORTREVISION=	1
CATEGORIES=	mail

MAINTAINER=	jsi@jules.de
COMMENT=	Multi-protocol e-mail migration proxy for Stalwart
WWW=		https://stalw.art/docs/migration/proxy/

LICENSE=			AGPL-3.0-only LicenseRef-SEL
LICENSE_COMB=			dual
LICENSE_NAME_LicenseRef-SEL=	Stalwart Enterprise License 2.0
LICENSE_FILE_AGPL-3.0-only=	${WRKSRC}/LICENSES/AGPL-3.0-only.txt
LICENSE_FILE_LicenseRef-SEL=	${WRKSRC}/LICENSES/LicenseRef-SEL.txt
LICENSE_PERMS_LicenseRef-SEL=	pkg-mirror auto-accept

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	stalwartlabs
GH_PROJECT=	proxy
USE_RC_SUBR=	stalwart_proxy

SUB_FILES=	pkg-message
SUB_LIST=	USERS=${USERS} \
		GROUPS=${GROUPS}

USERS=	stalwart-proxy
GROUPS=	stalwart-proxy

PORTEXAMPLES=	config.dovecot-postfix.toml config.stalwart-upgrade.toml \
		dovecot-postfix-trust.conf migrate_v015_to_plan.py \
		migrate_v016_to_plan.py

OPTIONS_DEFINE=	EXAMPLES

post-patch:
	@${REINPLACE_CMD} -E -e 's|/etc/proxy|${ETCDIR}|g' \
		-e 's|Run with:   proxy |Run with:   ${PORTNAME} |' \
		-e 's|^bind = \["\[::\]:([0-9]+)"\]|bind = ["0.0.0.0:\1", "[::]:\1"]|' \
		${WRKSRC}/resources/*.toml

post-install:
	${MV} ${STAGEDIR}${PREFIX}/bin/proxy ${STAGEDIR}${PREFIX}/bin/${PORTNAME}
	${MKDIR} ${STAGEDIR}${ETCDIR}/certs ${STAGEDIR}${ETCDIR}/mappings
	${INSTALL_DATA} ${WRKSRC}/resources/config.sample.toml \
		${STAGEDIR}${ETCDIR}/config.toml.sample
	${INSTALL_DATA} ${FILESDIR}/mappings.tsv.sample \
		${STAGEDIR}${ETCDIR}/mappings

post-install-EXAMPLES-on:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${PORTEXAMPLES:S|^|${WRKSRC}/resources/|} \
		${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
