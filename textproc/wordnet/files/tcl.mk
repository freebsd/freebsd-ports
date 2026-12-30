# The Tcl extension with the entire WordNet library inside
SHLIB_NAME?=	libtclwn2.so.0

SRCS=		stubs.c \
		binsrch.c morph.c search.c wnglobal.c \
		wnhelp.c wnrtl.c wnutil.c
.PATH:		${.CURDIR}/src ${.CURDIR}/lib

CFLAGS+=	-DUNIX -DHAVE_LANGINFO_CODESET -DDEFAULTPATH="\"${WN_DATA}\""
CFLAGS+=	-DDEFAULTBIN="\"${PREFIX}/bin\"" -Wno-parentheses
CFLAGS+=	-I${.CURDIR}/include -I${TCL_INCLUDEDIR}
LDADD+=		-L${LOCALBASE}/lib -l${TCL_LIB}

.include <bsd.lib.mk>
