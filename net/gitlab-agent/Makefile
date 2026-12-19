PORTNAME=	gitlab-agent
PORTVERSION=	${GITLAB_VERSION}
DISTVERSIONPREFIX=	v
PORTREVISION=	${GITLAB_PORTREVISION} # modify it in www/gitlab/Makefile.common
CATEGORIES=	net

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	GitLab kubernetes agent
WWW=		https://gitlab.com/gitlab-org/cluster-integration/gitlab-agent

LICENSE=	MIT

# bazel>=0:devel/bazel  \
BUILD_DEPENDS=	git>=0:devel/git \
		golangci-lint>=0:devel/golangci-lint

USES=		go:modules
USE_GITLAB=	yes
GL_ACCOUNT=	gitlab-org/cluster-integration
GO_MOD_DIST=	gitlab
GO_MODULE=	gitlab.com/gitlab-org/cluster-integration/gitlab-agent/v19

_BUILD_DATE=	$$(date -u "+%Y-%m-%d-%H%M UTC")
GO_TARGET=     ./cmd/kas
GO_BUILDFLAGS= -tags="tracer_static,tracer_static_jaeger" \
		-ldflags=" \
		-X 'gitlab.com/gitlab-org/cluster-integration/gitlab-agent/v19/cmd.Version=v${PORTVERSION}' \
		-X 'gitlab.com/gitlab-org/cluster-integration/gitlab-agent/v19/cmd.Commit=${GL_TAGNAME:C/^(........).*/\1/}' \
		-X 'gitlab.com/gitlab-org/cluster-integration/gitlab-agent/v19/cmd.BuildTime=${_BUILD_DATE}'"

PLIST_FILES=	bin/kas

# The go.mod has local path replaces (pkg/autoflow, pkg/protokit, pkg/tunnel).
# The framework's go-post-fetch hook runs "go mod download all" from the
# distdir, where only the bare go.mod has been fetched, and resolves those
# local paths relative to it. Extract each module's go.mod/go.sum from the
# main tarball first (this runs before go-post-fetch). Guard per file so a
# pkg/ dir left by an earlier fetch cannot skip modules added later.
post-fetch:
	${MKDIR} ${DISTDIR}/${DIST_SUBDIR}
	cd ${DISTDIR}/${DIST_SUBDIR} && \
	for mod in autoflow protokit tunnel; do \
		if [ ! -f pkg/$$mod/go.mod ] || [ ! -f pkg/$$mod/go.sum ]; then \
			${TAR} -xf "${DISTDIR}/${DIST_SUBDIR}/${DISTNAME}.tar.bz2" \
				--strip-components 1 --no-same-owner --no-same-permissions \
				"${DISTNAME}/pkg/$$mod/go.mod" "${DISTNAME}/pkg/$$mod/go.sum"; \
		fi; \
	done

do-install:
	${INSTALL_PROGRAM} ${WRKDIR}/bin/kas ${STAGEDIR}${PREFIX}/bin/kas

.include "${.CURDIR}/../../www/gitlab/Makefile.common"
.include <bsd.port.mk>
