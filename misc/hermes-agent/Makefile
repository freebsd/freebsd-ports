PORTNAME=	hermes-agent
PORTVERSION=	${HERMES_VERSION}
PORTREVISION=	2
CATEGORIES=	misc python
MASTER_SITES+=	LOCAL/olivier:webdist
DISTFILES+=	${PORTNAME}-web-dist-${PORTVERSION}${EXTRACT_SUFX}:webdist

MAINTAINER=	olivier@FreeBSD.org
COMMENT=	AI agent with built-in learning loop
WWW=		https://github.com/NousResearch/hermes-agent

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

# Upstream splits deps into a small `dependencies` core plus optional extras
# prepared by the bundled `pm` package manager (pm/, uv-backed; the old
# tools/lazy_deps.py pip path is a retired shim).  The port ships the
# provider-specific extras (acp, anthropic, edge-tts, exa-py, fal-client,
# firecrawl-py, parallel-web) as hard RUN_DEPENDS because
# patch-pm_install.py turns lazy installs off by default on FreeBSD -- pkg
# owns site-packages, so there is no runtime pip/uv fallback.
#
# firecrawl-anydoc (upstream core since v2026.8.31, 0.2.4 as of this release)
# is deliberately NOT listed: no port exists, and tools/read_extract.py
# guards the import and
# emits a teaching error naming the pip fallback, so the legacy-Office /
# ODF / EPUB read_file paths degrade instead of breaking the install.
#
# bash: the terminal tool runs every command through it (fd >9
# redirections, PIPESTATUS).
RUN_DEPENDS=	bash:shells/bash \
		${PYTHON_PKGNAMEPREFIX}agent-client-protocol>=0.9.0:devel/py-agent-client-protocol@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}anthropic>=0.87.0:misc/py-anthropic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}certifi>=2026.5.20:security/py-certifi@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}croniter>=6.0.0:sysutils/py-croniter@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}cryptography>=50.0.1:security/py-cryptography@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}edge-tts>=7.2.7:audio/py-edge-tts@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}exa-py>=2.10.2:www/py-exa-py@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}fal-client>=0.13.1:misc/py-fal-client@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}fastapi>=0.133.1:www/py-fastapi@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}fire>=0.7.1:devel/py-fire@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}firecrawl-py>=4.17.0:www/py-firecrawl-py@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}httptools>=0.6.3:www/py-httptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}httpx>=0.28.1:www/py-httpx@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}Jinja2>=3.1.6:devel/py-Jinja2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}markdown>=3.10.2:textproc/py-markdown@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}openai>=2.24.0:misc/py-openai@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>=26.0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}parallel-web>=0.4.2:www/py-parallel-web@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pathspec>=1.1.1:devel/py-pathspec@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pillow>=12.3.0:graphics/py-pillow@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pillow-heif>=1.4.0:graphics/py-pillow-heif@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}prompt-toolkit>=3.0.52:devel/py-prompt-toolkit@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}psutil>=7.2.2:sysutils/py-psutil@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ptyprocess>=0.7.0:sysutils/py-ptyprocess@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydantic2>=2.13.4:devel/py-pydantic2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyjwt>=2.14.0:www/py-pyjwt@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pysocks>0:net/py-pysocks@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-dotenv>=1.2.2:www/py-python-dotenv@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-multipart>=0.0.32:www/py-python-multipart@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>=6.0.3:devel/py-pyyaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}requests>=2.33.0:www/py-requests@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}rich>=14.3.3:textproc/py-rich@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ruamel.yaml>=0.18.17:devel/py-ruamel.yaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}snowballstemmer>=3.1.1:textproc/py-snowballstemmer@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}socksio>0:net/py-socksio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}starlette>=1.3.1:www/py-starlette@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tenacity>=9.1.4:devel/py-tenacity@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}tomli-w>=1.2.0:textproc/py-tomli-w@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}truststore>=0.10.4:security/py-truststore@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}urllib3>=2.8.0:net/py-urllib3@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}uvicorn>=0.41.0:www/py-uvicorn@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}watchfiles>=0.20:devel/py-watchfiles@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}websockets>=15.0.1:devel/py-websockets@${PY_FLAVOR}

USES=		gettext-runtime python shebangfix
USE_GITHUB=	yes
GH_ACCOUNT=	NousResearch
GH_PROJECT=	hermes-agent
GH_TAGNAME=	v${PORTVERSION}

USE_RC_SUBR=	hermes_dashboard hermes_gateway

SUB_FILES=	pkg-message

NO_BUILD=	yes

# Hermes is an application, not a Python library.  Upstream's Dockerfile,
# Nix flake, and Homebrew formula all install it into a private directory
# (/opt/hermes, the Nix store, libexec/ respectively) rather than into
# site-packages, because the project ships top-level packages with generic
# names (tools, agent, gateway, plugins, ...) and bare modules (cli.py,
# utils.py, ...) that would collide with other Python packages.  We follow
# the same convention: install the source tree under HERMES_LIBDIR and
# create thin wrapper scripts in ${PREFIX}/bin that inject HERMES_LIBDIR
# into sys.path before calling each entry point.
HERMES_LIBDIR=	${PREFIX}/lib/${PORTNAME}
# The wrapper must not run the base interpreter directly.  hermes-agent's
# runtime self-protection guard (agent/runtime_self_protection.py) protects
# the whole sys.prefix of the interpreter it runs from, and the base
# interpreter's prefix is ${PREFIX} itself -- so a base-interpreter wrapper
# would leave the agent unable to write anywhere under ${PREFIX} (its ports
# tree, its own install tree, ...).  A private virtualenv narrows the guard
# to the venv dir and the base interpreter's location.
#
# --system-site-packages: the runtime dependencies stay ports-tree packages
# in the base site-packages (see RUN_DEPENDS); the venv only provides its
# own sys.prefix.
# --copies: venv's bin/python* are symlinks by default, but this port's
# plist generation (post-install) only enumerates -type f / -type d, so a
# symlinked interpreter would go un-packaged.
# --without-pip: hermes uses upstream's pm (lazy installs off), not pip.
HERMES_VENV=	${HERMES_LIBDIR}/venv
HERMES_VENV_PYTHON=	${HERMES_VENV}/bin/python3

PLIST_SUB+=	HERMES_LIBDIR=${HERMES_LIBDIR:S,^${PREFIX}/,,}

# Web dashboard SPA (Vite/React) — upstream's release tarball does NOT ship
# a prebuilt web_dist/, only the source under web/.  Building it requires
# native node modules (lightningcss, @tailwindcss/oxide) that upstream only
# publishes for freebsd-x64 — no freebsd-arm64 binaries exist on npm —
# making the build impossible on non-amd64.  The bundle itself is static
# HTML/CSS/JS (NO_ARCH-safe), so we prebuild it once on amd64, ship it as
# a second distfile (LOCAL/<committer>:webdist), and drop it into place
# during extract.  web_server.py serves it from
# ${HERMES_LIBDIR}/hermes_cli/web_dist at runtime.
#
# How to (re)generate ${PORTNAME}-web-dist-${PORTVERSION}.tar.gz on every
# PORTVERSION bump (run on an amd64 host with node 24+):
#
#   1. Extract the upstream source tarball:
#        tar xzf ${DISTDIR}/NousResearch-${PORTNAME}-${PORTVERSION}-${GH_TAGNAME}_GH0.tar.gz
#        cd ${PORTNAME}-*
#   2. Install deps and build the SPA.  Since 0.23.2 the repo is a pnpm
#      workspace and refuses npm; upstream's provider requires the exact pnpm
#      pinned in pm/lock.json (12.15.0 here):
#        npm install --prefix /tmp/pnpm12 pnpm@12.15.0
#        export PATH=/tmp/pnpm12/node_modules/.bin:$PATH
#        pnpm_config_engine_strict=false \
#            node scripts/build/node-deps.mjs --source . --workspace web
#        node scripts/build/web.mjs
#      This writes the bundle to hermes_cli/web_dist/.  engines.node >=26
#      is policy only, node 24 builds the same bundle.
#   3. Repackage with a top-level dir whose name matches the distfile:
#        cp -a hermes_cli/web_dist /tmp/${PORTNAME}-web-dist-${PORTVERSION}
#        cd /tmp && tar --no-acls --no-xattrs --no-fflags --uid=0 --gid=0 \
#            -czf ${PORTNAME}-web-dist-${PORTVERSION}.tar.gz \
#            ${PORTNAME}-web-dist-${PORTVERSION}
#   4. Upload to LOCAL/<committer>'s distcache directory and drop a copy
#      into ${DISTDIR} so `make makesum` picks it up locally.
#   5. cd ${.CURDIR} && make makesum

# The Ink TUI (`hermes --tui`, also the dashboard Chat tab) is packaged
# separately as misc/hermes-tui so this port does not pull in node.  Both
# read HERMES_VERSION from Makefile.version: bump them together.

# Python packages that constitute the runtime app.  The bare top-level
# modules (cli.py, run_agent.py, registration_lifecycle.py, ...) are not
# listed: do-install globs every top-level *.py except setup.py, because
# upstream adds new leaf modules on most releases and a hardcoded list
# silently drops them (ModuleNotFoundError at runtime).
#
# This list has the same hazard and no glob to save it: a package added
# upstream must be added here or the app dies at import.  On every bump,
# diff the top-level dirs holding __init__.py against this list (0.22.5
# added pm, upstream's uv-backed dependency manager; 0.23.2 added
# hermes_agent, the module-move compat shims, and turned utils.py into
# utils/; 0.23.5 added persistence and session_rules; 0.23.6 added
# approval, bots, browser, speech and terminal_backends; 1.0.7 added
# hermes_secret_port; 1.1.1 added hermes_sdk).  evals/ and tests/
# are dev-only, deliberately excluded.
HERMES_PKGS=	acp_adapter agent approval bots browser cron gateway \
		hermes_agent hermes_cli hermes_platform hermes_sdk \
		hermes_secret_port persistence plugins pm providers \
		session_rules speech terminal_backends tools tui_gateway utils

SHEBANG_FILES=	*.py

PORTDOCS=	README.md SECURITY.md CONTRIBUTING.md AGENTS.md
OPTIONS_DEFINE=	DOCS

PLIST_FILES=	"@(,,0755) bin/hermes" \
		"@(,,0755) bin/hermes-agent" \
		"@(,,0755) bin/hermes-acp"

# Move the prebuilt web bundle (extracted to ${WRKDIR}/${PORTNAME}-web-dist-
# ${PORTVERSION}/ by bsd.port.mk) into hermes_cli/web_dist so do-install
# picks it up alongside the rest of the hermes_cli package.
post-extract:
	${MV} ${WRKDIR}/${PORTNAME}-web-dist-${PORTVERSION} \
		${WRKSRC}/hermes_cli/web_dist

# FreeBSD rc.d service backend.  A whole new module rather than a patch: the
# upstream per-platform layout is one gateway_<platform>.py per service manager
# (gateway_launchd.py, gateway_windows.py), and patch(1)/makepatch cannot create
# a file that has no .orig counterpart.  patch-hermes__cli_gateway.py wires the
# facade re-exports that make it reachable.
post-patch:
	${INSTALL_DATA} ${FILESDIR}/gateway_freebsd.py \
		${WRKSRC}/hermes_cli/gateway_freebsd.py

do-install:
	${MKDIR} ${STAGEDIR}${HERMES_LIBDIR}
	${PYTHON_CMD} -m venv --copies --system-site-packages \
		--without-pip ${STAGEDIR}${HERMES_VENV}
	# Strip the venv's activation scripts, the pyvenv.cfg 'command'
	# line, and the lib64 compatibility symlink: the first two hardcode
	# the build-time venv location (stage-qa rejects files that
	# reference the staging directory), and lib64 (a symlink to lib
	# that CPython's venv creates on 64-bit) is unneeded -- the wrapper
	# invokes the venv interpreter directly and the stdlib resolves to
	# lib -- while leaving it in place breaks plist generation, since
	# `find -type d` never enumerates a symlinked directory.
	${RM} -f ${STAGEDIR}${HERMES_VENV}/bin/Activate.ps1 \
		${STAGEDIR}${HERMES_VENV}/bin/activate \
		${STAGEDIR}${HERMES_VENV}/bin/activate.csh \
		${STAGEDIR}${HERMES_VENV}/bin/activate.fish \
		${STAGEDIR}${HERMES_VENV}/lib64
	${SED} -i '' '/^command = /d' ${STAGEDIR}${HERMES_VENV}/pyvenv.cfg
.for d in ${HERMES_PKGS}
	cd ${WRKSRC} && ${COPYTREE_SHARE} ${d} ${STAGEDIR}${HERMES_LIBDIR} \
		"! -name __pycache__ ! -name *.pyc"
.endfor
	cd ${WRKSRC} && for f in *.py; do \
		[ "$$f" = setup.py ] && continue; \
		${INSTALL_DATA} $$f ${STAGEDIR}${HERMES_LIBDIR}; \
	done
	${MKDIR} ${STAGEDIR}${PREFIX}/bin
	${SED} -e 's|%%HERMES_LIBDIR%%|${HERMES_LIBDIR}|g' \
		-e 's|%%DATADIR%%|${DATADIR}|g' \
		-e 's|%%LOCALBASE%%|${LOCALBASE}|g' \
		-e 's|%%HERMES_VENV_PYTHON%%|${HERMES_VENV_PYTHON}|g' \
		-e 's|%%ENTRY_MODULE%%|hermes_cli.main|g' \
		-e 's|%%ENTRY_FUNC%%|main|g' \
		${FILESDIR}/wrapper.in > ${STAGEDIR}${PREFIX}/bin/hermes
	${SED} -e 's|%%HERMES_LIBDIR%%|${HERMES_LIBDIR}|g' \
		-e 's|%%DATADIR%%|${DATADIR}|g' \
		-e 's|%%LOCALBASE%%|${LOCALBASE}|g' \
		-e 's|%%HERMES_VENV_PYTHON%%|${HERMES_VENV_PYTHON}|g' \
		-e 's|%%ENTRY_MODULE%%|run_agent|g' \
		-e 's|%%ENTRY_FUNC%%|main|g' \
		${FILESDIR}/wrapper.in > ${STAGEDIR}${PREFIX}/bin/hermes-agent
	${SED} -e 's|%%HERMES_LIBDIR%%|${HERMES_LIBDIR}|g' \
		-e 's|%%DATADIR%%|${DATADIR}|g' \
		-e 's|%%LOCALBASE%%|${LOCALBASE}|g' \
		-e 's|%%HERMES_VENV_PYTHON%%|${HERMES_VENV_PYTHON}|g' \
		-e 's|%%ENTRY_MODULE%%|acp_adapter.entry|g' \
		-e 's|%%ENTRY_FUNC%%|main|g' \
		${FILESDIR}/wrapper.in > ${STAGEDIR}${PREFIX}/bin/hermes-acp
# Since 0.22.5 the version comes from install-stamp.json beside pm/;
# without it hermes reports 0.0.0.  GIT_DIR keeps the script from
# reading the ports tree's git state when WRKDIR is inside it.
	cd ${WRKSRC} && ${SETENV} GIT_DIR=/nonexistent ${PYTHON_CMD} \
		scripts/write_install_stamp.py \
		-o ${STAGEDIR}${HERMES_LIBDIR}/install-stamp.json \
		--commit ${GH_TAGNAME} --base-version ${PORTVERSION} \
		--distance 0 --source freebsd-ports --update-mechanism external
	${MKDIR} ${STAGEDIR}${DATADIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} skills ${STAGEDIR}${DATADIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} optional-skills ${STAGEDIR}${DATADIR}

post-install:
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} ${HERMES_LIBDIR:S,^${PREFIX}/,,} ${DATADIR:S,^${PREFIX}/,,} \
			-type f >> ${TMPPLIST}
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} ${HERMES_LIBDIR:S,^${PREFIX}/,,} ${DATADIR:S,^${PREFIX}/,,} \
			-type d -mindepth 1 | ${SORT} -r | \
			${SED} 's|^|@dir |' >> ${TMPPLIST}

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
.for f in ${PORTDOCS}
	${INSTALL_DATA} ${WRKSRC}/${f} ${STAGEDIR}${DOCSDIR}
.endfor

.include "Makefile.version"
.include <bsd.port.mk>
