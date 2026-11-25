PORTNAME=	jeuclid
PORTVERSION=	3.1.14
CATEGORIES=	math java
MASTER_SITES=	https://repo1.maven.org/maven2/de/rototor/jeuclid/jeuclid-core/${PORTVERSION}/:core \
		https://repo1.maven.org/maven2/de/rototor/jeuclid/jeuclid-fop/${PORTVERSION}/:fop
DISTFILES=	jeuclid-core-${PORTVERSION}.jar:core	\
		jeuclid-fop-${PORTVERSION}.jar:fop
EXTRACT_ONLY=	#

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Java based MathML rendering solution
WWW=		https://jeuclid.sourceforge.net/

LICENSE=	APACHE20

RUN_DEPENDS=	apache-commons-logging>0:java/apache-commons-logging	\
		batik>0:graphics/batik	\
		fop>0:textproc/fop

USES=		java:run

#USE_GITHUB=	yes
#GH_ACCOUNT=	rototor

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	%%JAVAJARDIR%%/jeuclid-core-${PORTVERSION}.jar	\
		%%JAVAJARDIR%%/jeuclid-fop-${PORTVERSION}.jar	\
		%%JAVAJARDIR%%/jeuclid-core.jar	\
		%%JAVAJARDIR%%/jeuclid-fop.jar

do-install:
	${MKDIR} ${STAGEDIR}${JAVAJARDIR}
.for j in jeuclid-core jeuclid-fop
	${INSTALL_DATA} ${DISTDIR}/${j}-${PORTVERSION}.jar	\
		${STAGEDIR}${JAVAJARDIR}
	${RLN} ${STAGEDIR}${JAVAJARDIR}/${j}-${PORTVERSION}.jar	\
		${STAGEDIR}${JAVAJARDIR}/${j}.jar
.endfor

.include <bsd.port.mk>
