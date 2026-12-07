PORTNAME=	anope
DISTVERSION=	2.1.28
CATEGORIES=	irc
PKGNAMESUFFIX=	-devel-${FLAVOR}

MAINTAINER=	devnull@apt322.org
COMMENT=	Set of IRC services for IRC networks (development version)
WWW=		https://www.anope.org/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/docs/LICENSE.txt

FLAVORS=	default mysql
FLAVOR?=	${FLAVORS:[1]}

USES=		cmake cpe localbase:ldflags pkgconfig
USE_GITHUB=	yes
USE_RC_SUBR=	anope

CMAKE_ARGS=	-DINSTDIR:STRING="${PREFIX}/anope"

CONFLICTS_INSTALL=	anope

SUB_FILES=	pkg-message

USERS=		ircservices
GROUPS=		ircservices

OPTIONS_DEFINE=		LDAP MKPASSWD NLS SQLITE XMLRPC
OPTIONS_DEFAULT=	MKPASSWD OPENSSL SQLITE
OPTIONS_GROUP=		CRYPT REGEX
OPTIONS_GROUP_CRYPT=	ENC_ARGON ENC_POSIX
OPTIONS_GROUP_REGEX=	PCRE2 POSIX TRE
OPTIONS_SINGLE=		TLS
OPTIONS_SINGLE_TLS=	GNUTLS OPENSSL
OPTIONS_SUB=		yes

CRYPT_DESC=	Crypt Hashing Module
ENC_ARGON_DESC=	Argon2 hashing algorithm via libargon2
ENC_POSIX_DESC=	Posix crypto hashing
MKPASSWD_DESC=	Install anope-mkpasswd password hashing tool (requires Python)
PCRE2_DESC=	Perl Compatible Regular Expressions (v2) Support
POSIX_DESC=	POSIX Basic Regular Expression Support
TRE_DESC=	TRE Regex Support
XMLRPC_DESC=	Allow modules to send and receive XMLRPC

ENC_ARGON_LIB_DEPENDS=	libargon2.so:security/libargon2
GNUTLS_LIB_DEPENDS=	libgnutls.so:security/gnutls
LDAP_USES=		ldap
MKPASSWD_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}argon2-cffi>0:security/py-argon2-cffi@${PY_FLAVOR} \
			${PYTHON_PKGNAMEPREFIX}bcrypt>0:security/py-bcrypt@${PY_FLAVOR}
MKPASSWD_USES=		python:3.11+,run shebangfix
MKPASSWD_VARS=		SHEBANG_FILES=src/tools/anope-mkpasswd
NLS_USES=		gettext
OPENSSL_USES=		ssl
PCRE2_LIB_DEPENDS=	libpcre2-8.so:devel/pcre2
SQLITE_USES=		sqlite
TRE_LIB_DEPENDS=	libtre.so:textproc/libtre
XMLRPC_LIB_DEPENDS=	libxmlrpc.so:net/xmlrpc-c

.if ${FLAVOR} == mysql
USES+=		mysql
PLIST_SUB+=	MYSQL=""
.else
PLIST_SUB+=	MYSQL="@comment "
.endif

post-patch:
.if ${FLAVOR} == mysql
	@${REINPLACE_CMD} 's/"mysqlclient" "mariadb"/"mysqlclient" "mariadb" "libmariadb"/' \
		${WRKSRC}/modules/extra/mysql.cpp
	${LN} -s ${WRKSRC}/modules/extra/mysql.cpp ${WRKSRC}/modules/
.endif

post-patch-ENC_ARGON-on:
	${LN} -s ${WRKSRC}/modules/extra/enc_argon2.cpp ${WRKSRC}/modules/

post-patch-ENC_POSIX-on:
	${LN} -s ${WRKSRC}/modules/extra/enc_posix.cpp ${WRKSRC}/modules/

post-patch-GNUTLS-on:
	${LN} -s ${WRKSRC}/modules/extra/ssl_gnutls.cpp ${WRKSRC}/modules/

post-patch-LDAP-on:
	${LN} -s ${WRKSRC}/modules/extra/ldap.cpp ${WRKSRC}/modules/

post-patch-OPENSSL-on:
	${LN} -s ${WRKSRC}/modules/extra/ssl_openssl.cpp ${WRKSRC}/modules/

post-patch-PCRE2-on:
	${LN} -s ${WRKSRC}/modules/extra/regex_pcre2.cpp ${WRKSRC}/modules/

post-patch-POSIX-on:
	${LN} -s ${WRKSRC}/modules/extra/regex_posix.cpp ${WRKSRC}/modules/

post-patch-SQLITE-on:
	${LN} -s ${WRKSRC}/modules/extra/sqlite.cpp ${WRKSRC}/modules/

post-patch-TRE-on:
	${LN} -s ${WRKSRC}/modules/extra/regex_tre.cpp ${WRKSRC}/modules/

post-patch-XMLRPC-on:
	${LN} -s ${WRKSRC}/modules/extra/xmlrpc.cpp ${WRKSRC}/modules/

post-install-MKPASSWD-off:
	${RM} ${STAGEDIR}${PREFIX}/anope/bin/anope-mkpasswd

.include <bsd.port.mk>
