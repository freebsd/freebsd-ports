PORTNAME=	Alzabo
PORTVERSION=	0.92
PORTREVISION=	1
CATEGORIES=	devel databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Data modelling tool and RDBMS-OO mapper
WWW=		https://metacpan.org/release/Alzabo

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Class-Factory-Util>=0:devel/p5-Class-Factory-Util \
			p5-DBI>=0:databases/p5-DBI \
			p5-Exception-Class>=0:devel/p5-Exception-Class \
			p5-Params-Validate>=0:devel/p5-Params-Validate \
			p5-Tie-IxHash>=0:devel/p5-Tie-IxHash

USES=		perl5
USE_PERL5=	modbuild
NO_ARCH=	yes

EXAMPLES=	eg/alzabo_grep eg/alzabo_to_ascii eg/convert.pl \
		eg/reverse_cardinality.pl
EXAMPLESMASON=	mason/widgets/edit_field_checkbox \
		mason/widgets/edit_field_text_input \
		mason/widgets/edit_field_textarea \
		mason/widgets/fk_to_one_select mason/widgets/insert \
		mason/widgets/insert_or_update mason/widgets/update
PORTDOCS=	Changes README TODO
PORTEXAMPLES=	*

OPTIONS_DEFINE=	DOCS EXAMPLES

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}/mason
	${INSTALL_DATA} ${EXAMPLES:S|^|${WRKSRC}/|} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${EXAMPLESMASON:S|^|${WRKSRC}/|} ${STAGEDIR}${EXAMPLESDIR}/mason

.include <bsd.port.mk>
