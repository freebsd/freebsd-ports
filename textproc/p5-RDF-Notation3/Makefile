PORTNAME=	RDF-Notation3
PORTVERSION=	0.91
PORTREVISION=	2
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	RDF Notation3 parser
WWW=		https://metacpan.org/release/RDF-Notation3

BUILD_RUN_DEPENDS=	p5-RDF-Core>=0:textproc/p5-RDF-Core \
			p5-RDFStore>=0:textproc/p5-RDFStore \
			p5-XML-SAX>=0:textproc/p5-XML-SAX

USES=		perl5
USE_PERL5=	configure

post-patch:
	@${FIND} ${WRKSRC} -name "*.pm" | \
	${XARGS} ${REINPLACE_CMD} -i '' -e 's!^require 5.005_62;!!'
	${MV} ${WRKSRC}/doc/*.pod ${WRKSRC}/lib/RDF

.include <bsd.port.mk>
