PORTNAME=	jitsi
DISTVERSION=	1.1-19
PORTREVISION=	1
DISTVERSIONSUFFIX=	-g66f32c3
CATEGORIES=	net-im java
PKGNAMESUFFIX=	-srtp-native

MAINTAINER=	acm@FreeBSD.org
COMMENT=	Native libraties to speed up jitsi-srtp
WWW=		https://github.com/jitsi/jitsi-srtp/tree/master/src/main/native

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64 i386 powerpc64 powerpc64le

BUILD_DEPENDS=	jitsi-videobridge>=2.1.681:net-im/jitsi-videobridge

USES=		java ssl
USE_GITHUB=	yes
USE_LDCONFIG=	yes
GH_PROJECT=	${PORTNAME}-srtp
JAVA_VERSION=	17

PLIST_FILES=	lib/libjitsisrtp_1.1.so

do-build:
	${MKDIR} ${WRKSRC}/target/native/javah
	${FIND} ${WRKSRC}/src/main/java/org/jitsi/srtp/crypto -name "*.java" \
		-exec ${JAVAC} \
			-classpath ${JAVAJARDIR}/jitsi-videobridge.jar \
			-h ${WRKSRC}/src/main/native \
			$$(${BASENAME} {} .java) \;
	cd ${WRKSRC}/src/main/native && ${FIND} . -name "*.c" \
		-exec ${CC} ${CFLAGS} -Djitsisrtp_1_1_EXPORTS \
			-I${JAVA_HOME}/include \
			-I${JAVA_HOME}/include/freebsd \
			-I. \
			-I${OPENSSLINC} \
			-fPIC \
			-o $$(${BASENAME} {} .c).o \
			-c {} \;
	cd ${WRKSRC}/src/main/native && \
		${CC} ${CFLAGS} -fPIC -shared \
			-Wl,-soname,libjitsisrtp_1.1.so \
			-o libjitsisrtp_1.1.so *.o \
			-L${OPENSSLLIB} -lcrypto \
			-Wl,-rpath,${JAVA_HOME}/lib/server

do-install:
	${INSTALL_LIB} ${WRKSRC}/src/main/native/libjitsisrtp_1.1.so \
		${STAGEDIR}${PREFIX}/lib/

.include <bsd.port.mk>
