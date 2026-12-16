PORTNAME=	ecrire
DISTVERSION=	0.2.0
PORTEPOCH=	1
CATEGORIES=	editors enlightenment
MASTER_SITES=   http://download.enlightenment.org/rel/apps/${PORTNAME}/
DIST_SUBDIR=	enlightenment

MAINTAINER=	enlightenment@FreeBSD.org
COMMENT=	EFL (Enlightenment) graphical text editor
WWW=		https://www.enlightenment.org/

LIB_DEPENDS=	libefl.so:devel/efl

USES=		compiler:c11 desktop-file-utils gettext-runtime meson \
		localbase:ldflags pkgconfig tar:xz

.include <bsd.port.mk>
