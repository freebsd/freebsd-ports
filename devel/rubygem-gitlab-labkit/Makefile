PORTNAME=	gitlab-labkit
PORTVERSION=	5.13.0
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Instrumentation for GitLab
WWW=		https://about.gitlab.com/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-actionpack-gitlab>=5<8.2:www/rubygem-actionpack-gitlab \
		rubygem-activesupport-gitlab>=5<8.2:devel/rubygem-activesupport-gitlab \
		rubygem-google-protobuf-gitlab>=3.25<5:devel/rubygem-google-protobuf-gitlab \
		rubygem-grpc-gitlab>=1.75:net/rubygem-grpc-gitlab \
		rubygem-jaeger-client>=1.1.0<1.2:devel/rubygem-jaeger-client \
		rubygem-json_schemer>=2.3.0<3:devel/rubygem-json_schemer \
		rubygem-openssl3>=3.3.2<5:security/rubygem-openssl3 \
		rubygem-opentelemetry-exporter-otlp-gitlab>=0.31.0<1:devel/rubygem-opentelemetry-exporter-otlp-gitlab \
		rubygem-opentelemetry-instrumentation-all-gitlab>=0.89.0<1:devel/rubygem-opentelemetry-instrumentation-all-gitlab \
		rubygem-opentelemetry-sdk-gitlab>=1.10<2:devel/rubygem-opentelemetry-sdk-gitlab \
		rubygem-opentracing>=0.4<1:devel/rubygem-opentracing \
		rubygem-pg_query>=6.1.0<7:databases/rubygem-pg_query \
		rubygem-prometheus-client-mmap>=1.2.9<2:devel/rubygem-prometheus-client-mmap \
		rubygem-re2>=2.15<3:devel/rubygem-re2 \
		rubygem-redis-gitlab>3.0.0<6.0.0:databases/rubygem-redis-gitlab \
		rubygem-thrift>=0<0.25,1:devel/rubygem-thrift

USES=		gem

NO_ARCH=	yes

PLIST_FILES=	bin/labkit-logging

.include <bsd.port.mk>
