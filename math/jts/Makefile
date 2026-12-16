PORTNAME=	jts
DISTVERSION=	1.18.1
PORTREVISION=	4
DISTVERSIONPREFIX=	jts-
CATEGORIES=	math databases java

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	JTS Topology Suite
WWW=		https://github.com/locationtech/jts

LICENSE=	BSD-3-Clause EPL-2.0
LICENSE_COMB=	dual
LICENSE_FILE_BSD-3-Clause=	${WRKSRC}/LICENSE_EDLv1.txt
LICENSE_FILE_EPL-2.0=	${WRKSRC}/LICENSE_EPLv2.txt

BUILD_DEPENDS=	maven>0:devel/maven

USES=		java
JAVA_VERSION=	11+
USE_GITHUB=	yes
GH_ACCOUNT=	locationtech

MAKE_ENV+=	JAVA_HOME=${JAVA_HOME}

NO_ARCH=	yes

VER=		${PORTVERSION:tl}
JARFILES=	core/target/jts-core app/target/jts-app io/common/target/jts-io-common lab/target/jts-lab
JARDOCFILES=	io/common/target/jts-io-common core/target/jts-core lab/target/jts-lab
PLIST_SUB=	VERSION=${VER}

PORTDOCS=	*

OPTIONS_DEFINE=	DOCS

# The deps archive (GH_TUPLE) is a pre-populated maven local repository,
# built with the port's BUILD_DEPENDS maven.  Maven's default (super-POM)
# plugin versions differ between maven major versions (3.8 vs 3.9, ...),
# and the project does not pin the lifecycle plugins, so the archive must
# be rebuilt with a matching maven whenever the jts version, its
# dependencies, or the maven major version in the tree changes.  Otherwise
# the poudriere --offline build fails with
#     "Cannot access central (...) in offline mode"
# for a plugin version that is missing from the archive (e.g.
# maven-clean-plugin 3.2.0 with maven 3.9).
#
# to rebuild the deps archive:
#   1. set DEV_UPDATE_MODE=yes
#   2. make makesum build
#   3. upload the *-deps using: make pushToGH
#   4. set DEV_UPDATE_MODE=no
#   5. make clean makesum (re-fetches the updated archive, updates distinfo)

DEV_UPDATE_MODE=	no

.if (${DEV_UPDATE_MODE} == "yes")
pre-build:
	mkdir -p ${WRKDIR}/.m2
	cd ${WRKDIR}/.m2 && rm -Rf .git
	cd ${WRKDIR}/.m2 && git init
	cd ${WRKDIR}/.m2 && git remote add origin git@github.com:mfechner/freebsd-math-jts-deps.git
	cd ${WRKDIR}/.m2 && git fetch
	cd ${WRKDIR}/.m2 && rm -Rf repository
	cd ${WRKDIR}/.m2 && git checkout master
	cd ${WRKDIR}/.m2 && rm -Rf repository

post-build:
	@${ECHO} "(!!!) Please upload the maven repo using: make pushToGH"
.else
GH_TUPLE=	mfechner:freebsd-math-jts-deps:${VER}:m2
MASTER_SITES+=  LOCAL/mfechner/:m2
MVN_ARGS=	--offline

# Move the download deps to correct destination
post-patch:
	@${MV} ${WRKDIR}/freebsd-math-jts-deps-${VER} ${WRKDIR}/.m2
.endif

#-Dmaven.repo.local=${WRKDIR}/freebsd-math-jts-deps-${VER}/
do-build:
	@cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} \
		${LOCALBASE}/bin/mvn ${MVN_ARGS} \
		-fae clean install \
		-Dmaven.test.skip=true \
		-Duser.home=${WRKDIR}

do-install:
.for jar in ${JARFILES}
	@${INSTALL_DATA} ${WRKSRC}/modules/${jar}-${VER}.jar	\
		${STAGEDIR}${JAVALIBDIR}/
.endfor
	${RLN} ${STAGEDIR}${JAVALIBDIR}/jts-core-${VER}.jar ${STAGEDIR}${JAVALIBDIR}/jts-core.jar

do-install-DOCS-on:
.for jar in ${JARDOCFILES}
	@${INSTALL_DATA} ${WRKSRC}/modules/${jar}-${VER}-javadoc.jar	\
		${STAGEDIR}${JAVALIBDIR}/
.endfor

# Make sure you build the port before (not in poudriere, make build) with DEV_UPDATE_MODE=yes
# before you execute this target
pushToGH:
	@cd ${WRKDIR}/.m2
	cd ${WRKDIR}/.m2 && git add .
	cd ${WRKDIR}/.m2 && git status
	cd ${WRKDIR}/.m2 && git commit -m "Update deps for version ${VER}."
	read -p "Continue to push new version ${VER} to GH" dummy
	cd ${WRKDIR}/.m2 && git push -u origin master
	cd ${WRKDIR}/.m2 && git tag -f ${VER}
	cd ${WRKDIR}/.m2 && git push --tags -f

.include <bsd.port.mk>
