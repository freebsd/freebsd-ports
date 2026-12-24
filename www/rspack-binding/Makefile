PORTNAME=	rspack-binding
DISTVERSION=	2.3.4
DISTVERSIONPREFIX=	v
CATEGORIES=	www
MASTER_SITES=	https://github.com/web-infra-dev/rspack/archive/refs/tags/v${DISTVERSION}/:source \
		LOCAL/mfechner/${PORTNAME}/:cargo
DISTNAME=	rspack
# Only the source tarball is extracted; the vendored cargo registry is
# unpacked by hand in do-build.
EXTRACT_ONLY=	${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}.tar.gz
DISTFILES+=	${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}.tar.gz:source
# Vendored cargo registry for the offline build stage. Regenerate with
# "make make-cargo-vendor" (maintainer, needs network + lang/rust).
DISTFILES+=	${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-cargo.tar.xz:cargo
# The GitHub tarball's top-level directory drops the tag's "v"
# (rspack-2.3.4/, not rspack-v2.3.4/), which differs from the
# framework's default work/${DISTNAME}; point WRKSRC at the real dir
# so the license check and all do-build/do-install paths line up.
WRKSRC=	${WRKDIR}/${DISTNAME}-${DISTVERSION}

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Native FreeBSD x64 Node.js binding for the rspack bundler
WWW=	https://rspack.dev \	https://github.com/web-infra-dev/rspack

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

# Only x64 is supported: the JS loader in @rspack/binding 2.3.4 probes
# rspack.freebsd-x64.node / @rspack/binding-freebsd-x64 (x64 branch only).
ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	no freebsd-${ARCH} binding in @rspack/binding

# The Rust workspace uses edition 2024 (needs Rust >= 1.85); the lang/rust
# port builds rustc, cargo and rust-std as one package.
BUILD_DEPENDS=	rustc:lang/rust

NO_TEST_BUILD=	yes

# Upstream builds with a pinned nightly toolchain: their .cargo/config.toml
# carries nightly-only rustc flags (-Zshare-generics, -Zthreads) and
# [unstable] embed-metadata, and rust-toolchain.toml pins nightly-2026-11-13
# (rustup-only, ignored by the plain cargo from lang/rust). We build with
# stable instead, so do-build replaces the repo's .cargo/config.toml with a
# minimal one (the vendored source replacement + the CARGO_WORKSPACE_DIR env
# var some build scripts read) and sets RUSTC_BOOTSTRAP=1 so rustc accepts
# the #![feature] gates.
do-build:
	${TAR} -C ${WRKDIR} -xJf ${DISTDIR}/${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-cargo.tar.xz
	${MKDIR} -p ${WRKSRC}/.cargo
	${ECHO} '[env]' > ${WRKSRC}/.cargo/config.toml
	${ECHO} 'CARGO_WORKSPACE_DIR = { value = "", relative = true }' >> ${WRKSRC}/.cargo/config.toml
	${ECHO} '' >> ${WRKSRC}/.cargo/config.toml
	${ECHO} '[source.crates-io]' >> ${WRKSRC}/.cargo/config.toml
	${ECHO} 'replace-with = "vendored-sources"' >> ${WRKSRC}/.cargo/config.toml
	${ECHO} '[source.vendored-sources]' >> ${WRKSRC}/.cargo/config.toml
	${ECHO} 'directory = "${WRKDIR}/vendor"' >> ${WRKSRC}/.cargo/config.toml
	cd ${WRKSRC} && \
	RUSTC_BOOTSTRAP=1 CARGO_HOME=${WRKDIR}/cargo-home CARGO_NET_OFFLINE=true \
	cargo build -p rspack_node --release

do-install:
	${MKDIR} ${STAGEDIR}${LOCALBASE}/lib/node_modules/@rspack/binding
	# (COPYFILE does not exist in this tree - it silently expanded to
	# nothing and the shell tried to execute the .so: SIGSEGV in stage.)
	cp -f ${WRKSRC}/target/release/librspack_node.so \
		${STAGEDIR}${LOCALBASE}/lib/node_modules/@rspack/binding/rspack.freebsd-x64.node

# (for maintainers) helper target to (re)generate the vendored cargo
# registry distfile. Needs network access, so run it on a machine with
# internet (not inside poudriere) with lang/rust installed:
#   make make-cargo-vendor
#   # copy to distfiles/ and upload to freefall (see the printed lines)
#   make makesum
make-cargo-vendor:
	@cd ${WRKDIR} && ${RM} -rf vendor
	@(cd ${WRKSRC} && cargo vendor ${WRKDIR}/vendor)
	@(cd ${WRKDIR}/vendor && ${RM} -rf .cargo)
	@(cd ${WRKDIR} && ${TAR} -c -J -f ${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-cargo.tar.xz vendor)
	@${ECHO_CMD} "Copy locally: cp ${WRKDIR}/${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-cargo.tar.xz ${.CURDIR}/../../distfiles/"
	@${ECHO_CMD} "Please upload the file: scp ${WRKDIR}/${DISTNAME}-${DISTVERSIONPREFIX}${DISTVERSION}-cargo.tar.xz mfechner@freefall.freebsd.org:public_distfiles/rspack-binding/"

.include <bsd.port.mk>
