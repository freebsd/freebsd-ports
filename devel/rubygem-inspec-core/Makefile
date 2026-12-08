PORTNAME=	inspec-core
PORTVERSION=	7.2.1
PORTREVISION=	1
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	ruby@FreeBSD.org
COMMENT=	Framework to create end-to-end infrastructure tests
WWW=		https://github.com/inspec/inspec

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-addressable>=2.9<3:www/rubygem-addressable \
		rubygem-chef-licensing>=1.2.0:sysutils/rubygem-chef-licensing \
		rubygem-chef-telemetry>=1.0.8<2:sysutils/rubygem-chef-telemetry \
		rubygem-cookstyle>=0:devel/rubygem-cookstyle \
		rubygem-csv>=3.0<4:devel/rubygem-csv \
		rubygem-faraday>=1<3:www/rubygem-faraday \
		rubygem-faraday-follow_redirects>=0.3<1:www/rubygem-faraday-follow_redirects \
		rubygem-hashie5>=3.4<6.0:devel/rubygem-hashie5 \
		rubygem-license-acceptance>=0.2.13<3.0:sysutils/rubygem-license-acceptance \
		rubygem-method_source>=0.8<2.0:devel/rubygem-method_source \
		rubygem-mixlib-log>=3.0<4:devel/rubygem-mixlib-log \
		rubygem-multipart-post>=2.0<3:www/rubygem-multipart-post \
		rubygem-ostruct>=0.1<0.7:devel/rubygem-ostruct \
		rubygem-parallel1>=1.9<2:sysutils/rubygem-parallel1 \
		rubygem-parslet>=1.5<3.0:textproc/rubygem-parslet \
		rubygem-pry>=0.13<1:devel/rubygem-pry \
		rubygem-rspec>=3.9<3.14_99:devel/rubygem-rspec \
		rubygem-rspec-its>=1.2<3.0:devel/rubygem-rspec-its \
		rubygem-rubyzip>=1.2.2<4.0:archivers/rubygem-rubyzip \
		rubygem-semverse>=3.0<4:devel/rubygem-semverse \
		rubygem-sslshake>=1.2<2:security/rubygem-sslshake \
		rubygem-syslog>=0.1<1:devel/rubygem-syslog \
		rubygem-thor>=0.20<1.6.0:devel/rubygem-thor \
		rubygem-tomlrb2>=1.3<2.1:textproc/rubygem-tomlrb2 \
		rubygem-train-core>=3.16.5<4:net/rubygem-train-core \
		rubygem-tty-prompt>=0.17<1:devel/rubygem-tty-prompt \
		rubygem-tty-table>=0.10<1:devel/rubygem-tty-table

USES=		cpe gem
CPE_VENDOR=	chef
CPE_PRODUCT=	inspec

NO_ARCH=	yes

.include <bsd.port.mk>
