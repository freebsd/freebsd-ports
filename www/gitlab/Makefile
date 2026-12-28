PORTNAME=	gitlab-${FLAVOR:Uce}
PORTVERSION=	${GITLAB_VERSION}
DISTVERSIONPREFIX=	v
.if ${FLAVOR:U} == ee
DISTVERSIONSUFFIX=	-ee
.endif
PORTREVISION=	${GITLAB_PORTREVISION} # modify it in www/gitlab/Makefile.common
CATEGORIES=	www devel

# include patch to fix database migration
#https://gitlab.com/gitlab-org/gitlab/-/merge_requests/153560.patch
#PATCH_SITES=	https://gitlab.com/gitlab-org/gitlab/-/merge_requests/
#PATCHFILES+=	153560.patch:-p1 # https://gitlab.com/gitlab-org/gitlab/-/merge_requests/153560
# On FreeBSD the sass-embedded npm package has no platform binary: its
# child process dies at spawn and sass-loader gets EPIPE. Force the
# pure-JS dart-sass implementation in both rspack sass rules
# (config/rspack/loader_rules.js + config/rspack/stylesheets.mjs,
# identical in the foss and ee tarballs). Applied automatically from
# files/patch-* - no distinfo entry needed.

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Web GUI for managing git repositories
WWW=		https://gitlab.com/ \
		https://gitlab.com/gitlab-org/gitlab

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

# the rubygems of RUN_DEPENDS matches the order of the Gemfile
# which makes maintaining this long list much easier!
# devel/rubygem-parser is required for database upgrade process
# see https://gitlab.com/gitlab-org/gitlab/-/issues/350866
# mail/rubygem-net-smtp is required as ruby 3.1 removed it
# textproc/rubygem-psych is required
# mail/rubygem-net-pop is required as ruby 3.1 removed it
# rubygem-freezolite is required by bundled gem auto_freeze
# rubygem-erb-gitlab 6.0.4 (listed in lockfile, maybe bundled dep)
MY_DEPENDS=	gitaly>=${GITLAB_VERSION}:devel/gitaly \
	gitlab-elasticsearch-indexer>=5.15.0:textproc/gitlab-elasticsearch-indexer \
	gitlab-agent>=${GITLAB_VERSION}:net/gitlab-agent \
	gitlab-pages>=${GITLAB_VERSION}:www/gitlab-pages \
	gitlab-shell>=14.63.0:devel/gitlab-shell \
	gitlab-workhorse>=${GITLAB_VERSION}:www/gitlab-workhorse \
	gitlab-zoekt-indexer>=1.21.1:textproc/gitlab-zoekt-indexer \
	redis>=7.2:databases/redis \
	gtar>0:archivers/gtar \
	bash>0:shells/bash \
	rubygem-parser-gitlab>=3.3.12.0:devel/rubygem-parser-gitlab \
	rubygem-net-smtp>=0.5.1:mail/rubygem-net-smtp \
	rubygem-psych>=5.3.1:textproc/rubygem-psych \
	rubygem-net-pop>=0:mail/rubygem-net-pop \
	rubygem-rails-gitlab>=${RAILS_VERSION}<8.1:www/rubygem-rails-gitlab \
	rubygem-zeitwerk-gitlab>=2.6.18<2.6.19:devel/rubygem-zeitwerk-gitlab \
	rubygem-drb-gitlab>=2.2.3<3:devel/rubygem-drb-gitlab \
	rubygem-benchmark>=0.5.0<0.6:benchmarks/rubygem-benchmark \
	rubygem-bootsnap-gitlab>=1.26.1<1.27:devel/rubygem-bootsnap-gitlab \
	rubygem-ffi>=1.17.4<2:devel/rubygem-ffi \
	rubygem-openssl3>=3.3.3<3.4:security/rubygem-openssl3 \
	rubygem-gitlab-email_handler>=0.1.0<0.2:mail/rubygem-gitlab-email_handler \
	rubygem-gitlab-secret_detection>=0.48.0<1:security/rubygem-gitlab-secret_detection \
	rubygem-responders-rails-gitlab>=3.0<4.0:www/rubygem-responders-rails-gitlab \
	rubygem-sprockets-gitlab>=4.2.0<5:devel/rubygem-sprockets-gitlab \
	rubygem-sprockets-rails-rails-gitlab>=3.5.2<3.6:devel/rubygem-sprockets-rails-rails-gitlab \
	rubygem-view_component-rails-gitlab>=4.12.0<4.13:devel/rubygem-view_component-rails-gitlab \
	rubygem-pg-gitlab>=1.6.3<1.7:databases/rubygem-pg-gitlab \
	rubygem-faraday-gitlab>=2.14.3<3:www/rubygem-faraday-gitlab \
	rubygem-faraday-retry-gitlab>=2.4.0<3:www/rubygem-faraday-retry-gitlab \
	rubygem-logger-gitlab>=1.7.0<1.8:devel/rubygem-logger-gitlab \
	rubygem-declarative_policy>=2.3.0<2.4:security/rubygem-declarative_policy \
	rubygem-gitlab-glaz>=2.3.0<2.4:security/rubygem-gitlab-glaz \
	rubygem-coverband>=6.2.2<6.3:www/rubygem-coverband \
	rubygem-devise-rails-gitlab>=4.9.3<4.10:devel/rubygem-devise-rails-gitlab \
	rubygem-bcrypt>=3.1.22<3.2:security/rubygem-bcrypt \
	rubygem-doorkeeper-rails-gitlab>=5.9.9<6:security/rubygem-doorkeeper-rails-gitlab \
	rubygem-doorkeeper-openid_connect>=1.10.0<1.11:security/rubygem-doorkeeper-openid_connect \
	rubygem-doorkeeper-device_authorization_grant>=1.0.0<1.1:security/rubygem-doorkeeper-device_authorization_grant \
	rubygem-rexml-gitlab>=3.4.4<3.5:textproc/rubygem-rexml-gitlab \
	rubygem-ruby-saml-gitlab>=1.18.1<2:security/rubygem-ruby-saml-gitlab \
	rubygem-omniauth-saml-gitlab>=2.2.5<3:security/rubygem-omniauth-saml-gitlab \
	rubygem-omniauth-gl>=2.1.3<3:security/rubygem-omniauth-gl \
	rubygem-omniauth-auth0-gitlab>=3.1.1<3.2.0:net/rubygem-omniauth-auth0-gitlab \
	rubygem-omniauth-azure-activedirectory-v2>=2.4<3:net/rubygem-omniauth-azure-activedirectory-v2 \
	rubygem-omniauth-alicloud>=3.0.0<3.1:security/rubygem-omniauth-alicloud \
	rubygem-omniauth-github-gitlab>=2.0.1<2.1:net/rubygem-omniauth-github-gitlab \
	rubygem-omniauth-google-oauth2-gitlab>=1.2.2<2:net/rubygem-omniauth-google-oauth2-gitlab \
	rubygem-omniauth-oauth2-generic-gitlab>=0.2.2<0.3.0:security/rubygem-omniauth-oauth2-generic-gitlab \
	rubygem-omniauth-shibboleth-redux-gitlab>=2.0<3:security/rubygem-omniauth-shibboleth-redux-gitlab \
	rubygem-omniauth_openid_connect>=0.8.2<0.9:net/rubygem-omniauth_openid_connect \
	rubygem-openid_connect>=2.3.1<2.4:net/rubygem-openid_connect \
	rubygem-omniauth-atlassian-oauth2>=0.2.0<0.3:security/rubygem-omniauth-atlassian-oauth2 \
	rubygem-rack-oauth2-gitlab>=2.3.0<2.4:security/rubygem-rack-oauth2-gitlab \
	rubygem-jwt2>=2.10.2<2.11:www/rubygem-jwt2 \
	rubygem-gssapi>=1.3.1<1.4:security/rubygem-gssapi \
	rubygem-recaptcha>=5.12<6.0:devel/rubygem-recaptcha \
	rubygem-akismet>=3.0<4.0:devel/rubygem-akismet \
	rubygem-invisible_captcha>=2.3.0<2.4:graphics/rubygem-invisible_captcha \
	rubygem-devise-two-factor-rails-gitlab>=6.4.0<6.5:security/rubygem-devise-two-factor-rails-gitlab \
	rubygem-rqrcode-gitlab>=2.2.0<3:www/rubygem-rqrcode-gitlab \
	rubygem-webauthn>=3.4.4<4:security/rubygem-webauthn \
	rubygem-attr_encrypted>=4.2<5:security/rubygem-attr_encrypted \
	rubygem-validates_hostname-gitlab>=1.0.13<1.1.0:dns/rubygem-validates_hostname-gitlab \
	rubygem-rubyzip-gitlab>=2.4.1<2.5:archivers/rubygem-rubyzip-gitlab \
	rubygem-acme-client-gitlab>=2.0.36<3:security/rubygem-acme-client-gitlab \
	rubygem-browser5>=5.3.1<5.4:www/rubygem-browser5 \
	rubygem-ohai-gitlab>=19.1.53<19.2:sysutils/rubygem-ohai-gitlab \
	rubygem-gpgme-gitlab>=2.1.2<2.2:security/rubygem-gpgme-gitlab \
	rubygem-gitlab_omniauth-ldap-gitlab>=2.3.0<2.4.0:net/rubygem-gitlab_omniauth-ldap-gitlab \
	rubygem-net-ldap-gitlab>=0.20.0<0.21:net/rubygem-net-ldap-gitlab \
	rubygem-grape-gitlab>=3.2.1<4:devel/rubygem-grape-gitlab \
	rubygem-grape-entity>=1.1.0<1.2,1:devel/rubygem-grape-entity \
	rubygem-grape-path-helpers>=2.1.0<2.2:devel/rubygem-grape-path-helpers \
	rubygem-gitlab-grape-openapi>=0.12.1<0.13:devel/rubygem-gitlab-grape-openapi \
	rubygem-rack-cors>=2.0.1<2.1:www/rubygem-rack-cors \
	rubygem-graphql>=2.6.10<2.7:devel/rubygem-graphql \
	rubygem-apollo_upload_server>=2.1.8<2.2:net/rubygem-apollo_upload_server \
	rubygem-ffaker>=2.25.0<3:devel/rubygem-ffaker \
	rubygem-hashie-gitlab>=5.0.0<5.1:devel/rubygem-hashie-gitlab \
	rubygem-kaminari-rails-gitlab>=1.2.2<1.3:www/rubygem-kaminari-rails-gitlab \
	rubygem-hamlit-gitlab>=3.0.3<3.1:www/rubygem-hamlit-gitlab \
	rubygem-carrierwave-gitlab>=1.3.4<2.0:www/rubygem-carrierwave-gitlab \
	rubygem-mini_magick4>=4.12<5:graphics/rubygem-mini_magick4 \
	rubygem-marcel-gitlab>=1.0.4<1.1:devel/rubygem-marcel-gitlab \
	rubygem-prawn>=0:print/rubygem-prawn \
	rubygem-prawn-svg-gitlab>=0:print/rubygem-prawn-svg-gitlab \
	rubygem-fog-aws-gitlab>=3.33.5<4:net/rubygem-fog-aws-gitlab \
	rubygem-fog-core-gitlab>=2.5<3:devel/rubygem-fog-core-gitlab \
	rubygem-fog-google-gitlab>=1.32.0<1.33:net/rubygem-fog-google-gitlab \
	rubygem-fog-local-gitlab>=0.8<1.0:net/rubygem-fog-local-gitlab \
	rubygem-fog-aliyun-gitlab>=0.4.1<1.0:net/rubygem-fog-aliyun-gitlab \
	rubygem-gitlab-fog-azure-rm>=2.6.0<2.7:net/rubygem-gitlab-fog-azure-rm \
	rubygem-az-identity>=0.2<1:security/rubygem-az-identity \
	rubygem-redis-cloud-auth>=0.2<1:databases/rubygem-redis-cloud-auth \
	rubygem-google-apis-storage_v1-gitlab>=0.66<1:devel/rubygem-google-apis-storage_v1-gitlab \
	rubygem-google-cloud-storage-gitlab>=1.62.2<1.63:net/rubygem-google-cloud-storage-gitlab \
	rubygem-google-apis-core-gitlab>=0.18.0<0.19:devel/rubygem-google-apis-core-gitlab \
	rubygem-google-apis-compute_v1-gitlab>=0.154.0<0.155:devel/rubygem-google-apis-compute_v1-gitlab \
	rubygem-google-apis-container_v1>=0.119.0<0.120:devel/rubygem-google-apis-container_v1 \
	rubygem-google-apis-container_v1beta1>=0.107.0<0.108:devel/rubygem-google-apis-container_v1beta1 \
	rubygem-google-apis-cloudbilling_v1>=0.41.0<0.42:devel/rubygem-google-apis-cloudbilling_v1 \
	rubygem-google-apis-cloudresourcemanager_v1-gitlab>=0.45.0<0.46:devel/rubygem-google-apis-cloudresourcemanager_v1-gitlab \
	rubygem-google-apis-iam_v1-gitlab>=0.79.0<0.80:devel/rubygem-google-apis-iam_v1-gitlab \
	rubygem-google-apis-serviceusage_v1>=0.28.0<0.29:devel/rubygem-google-apis-serviceusage_v1 \
	rubygem-google-apis-sqladmin_v1beta4-gitlab>=0.41.0<0.42:devel/rubygem-google-apis-sqladmin_v1beta4-gitlab \
	rubygem-google-apis-androidpublisher_v3-gitlab>=0.107.0<0.108:devel/rubygem-google-apis-androidpublisher_v3-gitlab \
	rubygem-googleauth-gitlab>=1.14<2:security/rubygem-googleauth-gitlab \
	rubygem-google-cloud-artifact_registry-v1>=0.11.0<0.12:textproc/rubygem-google-cloud-artifact_registry-v1 \
	rubygem-google-cloud-compute-v1>=2.6.0<2.7:net/rubygem-google-cloud-compute-v1 \
	rubygem-seed-fu-gitlab>=2.3.9<2.4.0:databases/rubygem-seed-fu-gitlab \
	rubygem-elasticsearch-model-gitlab>=7.2<8:textproc/rubygem-elasticsearch-model-gitlab \
	rubygem-elasticsearch-rails7>=7.2<8:textproc/rubygem-elasticsearch-rails7 \
	rubygem-elasticsearch-api-gitlab>=7.17.11<7.18:textproc/rubygem-elasticsearch-api-gitlab \
	rubygem-aws-sdk-core-gitlab>=3.269.0<3.270:devel/rubygem-aws-sdk-core-gitlab \
	rubygem-aws-sdk-cloudformation-gitlab>=1.157<2:devel/rubygem-aws-sdk-cloudformation-gitlab \
	rubygem-aws-sdk-s3-gitlab>=1.243.0<1.244:devel/rubygem-aws-sdk-s3-gitlab \
	rubygem-faraday-typhoeus-gitlab>=1.1<2:www/rubygem-faraday-typhoeus-gitlab \
	rubygem-faraday_middleware-aws-sigv4-gitlab>=1.0.2<1.1:devel/rubygem-faraday_middleware-aws-sigv4-gitlab \
	rubygem-typhoeus-gitlab>=1.4.0<1.5:www/rubygem-typhoeus-gitlab \
	rubygem-html-pipeline-gitlab>=2.14.3<2.15:textproc/rubygem-html-pipeline-gitlab \
	rubygem-gitlab-markup>=2.2.0<2.3:textproc/rubygem-gitlab-markup \
	rubygem-commonmarker0>=0.23.12<0.24:textproc/rubygem-commonmarker0 \
	rubygem-kramdown-gitlab>=2.5.2<2.6:textproc/rubygem-kramdown-gitlab \
	rubygem-redcloth-gitlab>=4.3.3<4.4.0:www/rubygem-redcloth-gitlab \
	rubygem-org-ruby>=0.9.12<0.10.0:textproc/rubygem-org-ruby \
	rubygem-creole>=0.5.0<0.6.0:textproc/rubygem-creole \
	rubygem-wikicloth081>=0.8.1<0.8.2:textproc/rubygem-wikicloth081 \
	rubygem-asciidoctor>=2.0.26<2.1.0:textproc/rubygem-asciidoctor \
	rubygem-asciidoctor-include-ext>=0.4.0<0.5.0:textproc/rubygem-asciidoctor-include-ext \
	rubygem-asciidoctor-plantuml00>=0.0.16<0.1:textproc/rubygem-asciidoctor-plantuml00 \
	rubygem-asciidoctor-kroki>=0.10.0<0.11:textproc/rubygem-asciidoctor-kroki \
	rubygem-rouge-gitlab>=5.1.0<5.2:textproc/rubygem-rouge-gitlab \
	rubygem-truncato>=0.7.13<0.8.0:textproc/rubygem-truncato \
	rubygem-nokogiri>=1.19.7<2:textproc/rubygem-nokogiri \
	rubygem-gitlab-glfm-markdown>=0.1.7<0.2:textproc/rubygem-gitlab-glfm-markdown \
	rubygem-tanuki_emoji>=0.13<1:graphics/rubygem-tanuki_emoji \
	rubygem-unicode-emoji>=4.0.4<5:devel/rubygem-unicode-emoji \
	rubygem-icalendar-gitlab>=2.13.0<2.14:devel/rubygem-icalendar-gitlab \
	rubygem-diffy>=3.4.4<4:textproc/rubygem-diffy \
	rubygem-rack-gitlab>=2.2.25<2.3:www/rubygem-rack-gitlab \
	rubygem-rack-timeout>=0.7.0<0.8:www/rubygem-rack-timeout \
	rubygem-puma-gitlab>=8.0.2<9:www/rubygem-puma-gitlab \
	rubygem-sd_notify>=0.1.1<0.2:devel/rubygem-sd_notify \
	rubygem-state_machines-activerecord-gitlab>=0.100.0<0.101.0:databases/rubygem-state_machines-activerecord-gitlab \
	rubygem-sidekiq-gitlab>=7.3.9:devel/rubygem-sidekiq-gitlab \
	rubygem-sidekiq-cron-rails-gitlab>=2.4.0<2.5:devel/rubygem-sidekiq-cron-rails-gitlab \
	rubygem-fugit-gitlab>=1.11.2<1.11.3:devel/rubygem-fugit-gitlab \
	rubygem-httparty-gitlab>=0.24.2<0.25:www/rubygem-httparty-gitlab \
	rubygem-rainbow>=3.1.1<4.0:devel/rubygem-rainbow \
	rubygem-ruby-progressbar>=1.11<2:devel/rubygem-ruby-progressbar \
	rubygem-re2>=2.29.0<3:devel/rubygem-re2 \
	rubygem-semver_dialects-gitlab>=4.1.3<5:devel/rubygem-semver_dialects-gitlab \
	rubygem-version_sorter>=2.3<3:textproc/rubygem-version_sorter \
	rubygem-js_regex>=3.13.0<4.0:textproc/rubygem-js_regex \
	rubygem-device_detector>=1.1.3:devel/rubygem-device_detector \
	rubygem-redis-gitlab>=5.4.1<5.5:databases/rubygem-redis-gitlab \
	rubygem-redis-client>=0.30.1<1:databases/rubygem-redis-client \
	rubygem-redis-cluster-client>=0.18.1<1:databases/rubygem-redis-cluster-client \
	rubygem-redis-clustering-gitlab>=5.4.1<5.5:databases/rubygem-redis-clustering-gitlab \
	rubygem-connection_pool-gitlab>=2.5.5<2.6:net/rubygem-connection_pool-gitlab \
	rubygem-redis-actionpack-rails-gitlab>=5.5.0<5.6:databases/rubygem-redis-actionpack-rails-gitlab \
	rubygem-jira-ruby-gitlab>=3.2.0<3.3:devel/rubygem-jira-ruby-gitlab \
	rubygem-atlassian-jwt>=0.2.1<0.3.0:www/rubygem-atlassian-jwt \
	rubygem-slack-messenger>=2.3.5<2.4.0:devel/rubygem-slack-messenger \
	rubygem-kubeclient>=4.12.0<4.13.0:www/rubygem-kubeclient \
	rubygem-ruby-openai37>=3.7<4:www/rubygem-ruby-openai37 \
	rubygem-circuitbox>=2.0.0<2.1:www/rubygem-circuitbox \
	rubygem-sanitize>=7.0.1<7.1:textproc/rubygem-sanitize \
	rubygem-babosa>=2.0<3:textproc/rubygem-babosa \
	rubygem-loofah-gitlab>=2.25.3<2.26:textproc/rubygem-loofah-gitlab \
	rubygem-licensee-gitlab>=10.0.0<11:devel/rubygem-licensee-gitlab \
	rubygem-charlock_holmes>=0.7.9<0.8:textproc/rubygem-charlock_holmes \
	rubygem-ruby-magic>=0.6<1:devel/rubygem-ruby-magic \
	rubygem-fast_blank>=1.0.1<1.1:devel/rubygem-fast_blank \
	rubygem-gitlab-chronic>=0.10.6<0.11.0:devel/rubygem-gitlab-chronic \
	rubygem-gitlab_chronic_duration>=0.12<1:devel/rubygem-gitlab_chronic_duration \
	rubygem-rack-proxy-gitlab>=0.8.3<0.9.0:www/rubygem-rack-proxy-gitlab \
	rubygem-cssbundling-rails-rails-gitlab>=1.4.3<1.5:www/rubygem-cssbundling-rails-rails-gitlab \
	rubygem-terser>=1.0.2<1.0.3:textproc/rubygem-terser \
	rubygem-click_house-client>=0.14.0<0.15:databases/rubygem-click_house-client \
	rubygem-nats-pure-gitlab>=2.5.0<2.6:net/rubygem-nats-pure-gitlab \
	rubygem-addressable>=2.9<3:www/rubygem-addressable \
	rubygem-gon-rails-gitlab>=6.6.0<6.7:www/rubygem-gon-rails-gitlab \
	rubygem-request_store>=1.7.0<1.8:devel/rubygem-request_store \
	rubygem-base32>=0.3.4<0.4.0:converters/rubygem-base32 \
	rubygem-gitlab-license>=2.6<3:devel/rubygem-gitlab-license \
	rubygem-rack-attack-gitlab>=6.8.0<6.9:www/rubygem-rack-attack-gitlab \
	rubygem-sentry-ruby>=5.23.0<5.24:devel/rubygem-sentry-ruby \
	rubygem-sentry-rails>=5.23.0<5.24:devel/rubygem-sentry-rails \
	rubygem-sentry-sidekiq>=5.23.0<5.24:devel/rubygem-sentry-sidekiq \
	rubygem-pg_query>=6.2.2<6.3:databases/rubygem-pg_query \
	rubygem-css_parser1>=1.22<2:textproc/rubygem-css_parser1 \
	rubygem-premailer-rails-rails-gitlab>=1.12.0<1.13:mail/rubygem-premailer-rails-rails-gitlab \
	rubygem-apnotic>=1.8<2:net/rubygem-apnotic \
	rubygem-gitlab-labkit>=5.13.0<5.14:devel/rubygem-gitlab-labkit \
	rubygem-thrift>=0.22.0,1<0.23,1:devel/rubygem-thrift \
	rubygem-rails-i18n-rails-gitlab>=8.1.0<9:devel/rubygem-rails-i18n-rails-gitlab \
	rubygem-gettext_i18n_rails-gitlab>=1.13.0<1.14:devel/rubygem-gettext_i18n_rails-gitlab \
	rubygem-gettext>=3.5.2<4:devel/rubygem-gettext \
	rubygem-batch-loader>=2.0.5<2.1:devel/rubygem-batch-loader \
	rubygem-tty-prompt>=0.23<1:devel/rubygem-tty-prompt \
	rubygem-peek-rails-gitlab>=1.1<2.0:devel/rubygem-peek-rails-gitlab \
	rubygem-snowplow-tracker>=0.8.0<1:devel/rubygem-snowplow-tracker \
	rubygem-webrick>=1.9.0<1.10:www/rubygem-webrick \
	rubygem-prometheus-client-mmap>=1.8.0<1.9:devel/rubygem-prometheus-client-mmap \
	rubygem-async-gitlab>=2.45.0<2.46:devel/rubygem-async-gitlab \
	rubygem-io-event-gitlab>=1.21.1<2:devel/rubygem-io-event-gitlab \
	rubygem-gitlab-security_report_schemas>=0.2.1.min15.0.0.max15.2.4<0.2.1.min15.0.0.max15.2.5:devel/rubygem-gitlab-security_report_schemas \
	rubygem-vite_rails-gitlab>=3.10.0<3.11:devel/rubygem-vite_rails-gitlab \
	rubygem-vite_ruby-gitlab>=3.10.1<3.11:devel/rubygem-vite_ruby-gitlab \
	rubygem-js-routes-gitlab>=2.3<2.4:www/rubygem-js-routes-gitlab \
	rubygem-opentelemetry-sdk-gitlab>=1.10.0:devel/rubygem-opentelemetry-sdk-gitlab \
	rubygem-opentelemetry-exporter-otlp-gitlab>=0.31.1:devel/rubygem-opentelemetry-exporter-otlp-gitlab \
	rubygem-opentelemetry-instrumentation-active_support-gitlab>=0.10.0:devel/rubygem-opentelemetry-instrumentation-active_support-gitlab \
	rubygem-opentelemetry-instrumentation-action_pack-gitlab>=0.15.1:devel/rubygem-opentelemetry-instrumentation-action_pack-gitlab \
	rubygem-opentelemetry-instrumentation-active_job-gitlab>=0.10.1:devel/rubygem-opentelemetry-instrumentation-active_job-gitlab \
	rubygem-opentelemetry-instrumentation-active_record-gitlab>=0.11.1:devel/rubygem-opentelemetry-instrumentation-active_record-gitlab \
	rubygem-opentelemetry-instrumentation-action_view-gitlab>=0.7.2:devel/rubygem-opentelemetry-instrumentation-action_view-gitlab \
	rubygem-opentelemetry-instrumentation-aws_sdk-gitlab>=0.5.4:devel/rubygem-opentelemetry-instrumentation-aws_sdk-gitlab \
	rubygem-opentelemetry-instrumentation-http-gitlab>=0.23.4:devel/rubygem-opentelemetry-instrumentation-http-gitlab \
	rubygem-opentelemetry-instrumentation-concurrent_ruby-gitlab>=0.24.0:devel/rubygem-opentelemetry-instrumentation-concurrent_ruby-gitlab \
	rubygem-opentelemetry-instrumentation-ethon-gitlab>=0.26.0:devel/rubygem-opentelemetry-instrumentation-ethon-gitlab \
	rubygem-opentelemetry-instrumentation-excon-gitlab>=0.26.1:devel/rubygem-opentelemetry-instrumentation-excon-gitlab \
	rubygem-opentelemetry-instrumentation-faraday-gitlab>=0.30.1:devel/rubygem-opentelemetry-instrumentation-faraday-gitlab \
	rubygem-opentelemetry-instrumentation-grape-gitlab>=0.5.1<0.8:devel/rubygem-opentelemetry-instrumentation-grape-gitlab \
	rubygem-opentelemetry-instrumentation-graphql-gitlab>=0.31.2:devel/rubygem-opentelemetry-instrumentation-graphql-gitlab \
	rubygem-opentelemetry-instrumentation-http_client-gitlab>=0.26.1:devel/rubygem-opentelemetry-instrumentation-http_client-gitlab \
	rubygem-opentelemetry-instrumentation-net_http-gitlab>=0.26.1:devel/rubygem-opentelemetry-instrumentation-net_http-gitlab \
	rubygem-opentelemetry-instrumentation-pg-gitlab>=0.34.1:devel/rubygem-opentelemetry-instrumentation-pg-gitlab \
	rubygem-opentelemetry-instrumentation-rack-gitlab>=0.29.0:devel/rubygem-opentelemetry-instrumentation-rack-gitlab \
	rubygem-opentelemetry-instrumentation-rails-gitlab>=0.39.1:devel/rubygem-opentelemetry-instrumentation-rails-gitlab \
	rubygem-opentelemetry-instrumentation-rake-gitlab>=0.5.0:devel/rubygem-opentelemetry-instrumentation-rake-gitlab \
	rubygem-opentelemetry-instrumentation-redis-gitlab>=0.28.0:devel/rubygem-opentelemetry-instrumentation-redis-gitlab \
	rubygem-opentelemetry-instrumentation-sidekiq-gitlab>=0.28.1:devel/rubygem-opentelemetry-instrumentation-sidekiq-gitlab \
	rubygem-warning>=1.5.0<1.6:devel/rubygem-warning \
	rubygem-git>=1.19.1<2:devel/rubygem-git \
	rubygem-gitlab-dangerfiles>=4.16.0<4.17:devel/rubygem-gitlab-dangerfiles \
	rubygem-rspec>=3.13.2<4:devel/rubygem-rspec \
	rubygem-octokit-gitlab>=9.0<10:net/rubygem-octokit-gitlab \
	rubygem-faraday-multipart>=1.2.0<2:www/rubygem-faraday-multipart \
	rubygem-gitlab-mail_room>=1.2.1<1.3.0:mail/rubygem-gitlab-mail_room \
	rubygem-email_reply_trimmer-gitlab>=0.4<0.5:mail/rubygem-email_reply_trimmer-gitlab \
	rubygem-html2text>=0.4.0:textproc/rubygem-html2text \
	rubygem-stackprof>=0.2.28<0.3:devel/rubygem-stackprof \
	rubygem-rbtrace>=0.5.5<1.0:devel/rubygem-rbtrace \
	rubygem-memory_profiler>=1.1.0<2.0:devel/rubygem-memory_profiler \
	rubygem-oauth2-gitlab>=2.0.25<3:net/rubygem-oauth2-gitlab \
	rubygem-health_check-rails-gitlab>=3.0<4:devel/rubygem-health_check-rails-gitlab \
	rubygem-vmstat>=2.3.1<2.4.0:sysutils/rubygem-vmstat \
	rubygem-sys-filesystem-gitlab>=1.5.5<1.6:sysutils/rubygem-sys-filesystem-gitlab \
	rubygem-net-ntp>0:net/rubygem-net-ntp \
	rubygem-ssh_data>=2.1<3:security/rubygem-ssh_data \
	rubygem-spamcheck>=1.3.3<1.4:net/rubygem-spamcheck \
	rubygem-gitaly>=19.6.0<19.7:net/rubygem-gitaly \
	rubygem-gitlab-kas-grpc>=${GITLAB_KAS_GRPC_VERSION}:net/rubygem-gitlab-kas-grpc \
	rubygem-gitlab-orbit-proto>=1.2.1<1.3:net/rubygem-gitlab-orbit-proto \
	rubygem-grpc-gitlab>=1.81.0<1.82:net/rubygem-grpc-gitlab \
	rubygem-google-protobuf-gitlab>=4.36.0<5:devel/rubygem-google-protobuf-gitlab \
	rubygem-toml-rb>=4.2.2<5:www/rubygem-toml-rb \
	rubygem-flipper-gitlab>=1.3.6<1.4:devel/rubygem-flipper-gitlab \
	rubygem-flipper-active_record-rails-gitlab>=1.3.6<1.4:databases/rubygem-flipper-active_record-rails-gitlab \
	rubygem-flipper-active_support_cache_store-rails-gitlab>=1.3.6<1.4:devel/rubygem-flipper-active_support_cache_store-rails-gitlab \
	rubygem-gitlab-experiment>=2.1.0<2.2:devel/rubygem-gitlab-experiment \
	rubygem-lograge-rails-gitlab>=0.11.2<1.0:www/rubygem-lograge-rails-gitlab \
	rubygem-grape_logging-gitlab>=3.0.1<4:devel/rubygem-grape_logging-gitlab \
	rubygem-gitlab-net-dns>=0.15.0<0.16:dns/rubygem-gitlab-net-dns \
	rubygem-countries>=4.1.3<4.2.0:devel/rubygem-countries \
	rubygem-retriable-gitlab>=3.1.2<3.2.0:devel/rubygem-retriable-gitlab \
	rubygem-lru_redux>0:devel/rubygem-lru_redux \
	rubygem-mail-gitlab>=2.9.0<2.9.1:mail/rubygem-mail-gitlab \
	rubygem-aws-actionmailer-ses-gitlab>=1.2.0<2:mail/rubygem-aws-actionmailer-ses-gitlab \
	rubygem-lockbox>=1.4.1<1.5:security/rubygem-lockbox \
	rubygem-valid_email>=0.1<1:mail/rubygem-valid_email \
	rubygem-jsonb_accessor>=1.4<2:www/rubygem-jsonb_accessor \
	rubygem-json2>=2.21.2<2.22:devel/rubygem-json2 \
	rubygem-json_schemer>=2.4.0<2.5:devel/rubygem-json_schemer \
	rubygem-oj-gitlab>=3.17.8<3.18:devel/rubygem-oj-gitlab \
	rubygem-oj-introspect>=0.9<1:devel/rubygem-oj-introspect \
	rubygem-multi_json-gitlab>=1.17.0<1.18:devel/rubygem-multi_json-gitlab \
	rubygem-yajl-ruby>=1.4.3<1.5:devel/rubygem-yajl-ruby \
	rubygem-webauthn>=3.4.0<4:security/rubygem-webauthn \
	rubygem-ipaddress>=0.8.3<0.9:net/rubygem-ipaddress \
	rubygem-parslet1>=1.8<2:textproc/rubygem-parslet1 \
	rubygem-ed25519>=1.4.0<1.5:security/rubygem-ed25519 \
	rubygem-cvss-suite>=4.1.2<4.2:security/rubygem-cvss-suite \
	rubygem-zstd-ruby-gitlab>=2.0.8<3:devel/rubygem-zstd-ruby-gitlab \
	rubygem-arr-pm>=0.0.12<0.1:devel/rubygem-arr-pm \
	rubygem-devfile>=0.5.6<0.6:net/rubygem-devfile \
	rubygem-hashdiff-gitlab>=1.2.1<1.3:devel/rubygem-hashdiff-gitlab \
	rubygem-CFPropertyList-gitlab>=3.0.7<3.1:devel/rubygem-CFPropertyList-gitlab \
	rubygem-app_store_connect>=0:net/rubygem-app_store_connect \
	rubygem-telesignenterprise>=2.6<3:devel/rubygem-telesignenterprise \
	rubygem-base6402>=0.2.0<0.3:converters/rubygem-base6402 \
	rubygem-net-protocol-gitlab>=0.2.2<0.3:net/rubygem-net-protocol-gitlab \
	rubygem-nkf-gitlab>=0.2.0<0.3:net/rubygem-nkf-gitlab \
	rubygem-resolv-replace>=0.2.0<0.3:dns/rubygem-resolv-replace \
	rubygem-net-http-gitlab>=0.6.0<0.6.1:www/rubygem-net-http-gitlab \
	rubygem-uri-gitlab>=1.1.2<1.2:net/rubygem-uri-gitlab \
	rubygem-duo_api>=1.6<2:security/rubygem-duo_api \
	rubygem-gitlab-sdk>=0.3.0<0.4:devel/rubygem-gitlab-sdk \
	rubygem-paper_trail>=17.0<18:devel/rubygem-paper_trail \
	rubygem-i18n_data>=0.13.1<1:devel/rubygem-i18n_data \
	rubygem-gitlab-cloud-connector>=1.56<2:security/rubygem-gitlab-cloud-connector \
	rubygem-gvltools>=0.5.0<0.6:devel/rubygem-gvltools \
	rubygem-gitlab_query_language>=0.44.0<0.45:devel/rubygem-gitlab_query_language \
	rubygem-zlib>=3.2.3<4:devel/rubygem-zlib \
	rubygem-license_finder-gitlab>=7.2.1<8:devel/rubygem-license_finder-gitlab \
	rubygem-google-cloud-profiler-v2>=0.3<1:textproc/rubygem-google-cloud-profiler-v2 \
	rubygem-parallel-gitlab>=1.28.0<2:sysutils/rubygem-parallel-gitlab \
	rubygem-google-cloud-storage_transfer-gitlab>=1.2.0<1.3:net/rubygem-google-cloud-storage_transfer-gitlab \
	rubygem-minitest>=5.27<6:devel/rubygem-minitest \
	rubygem-grpc-tools>=1.83.0<1.84:net/rubygem-grpc-tools \
	rubygem-opensearch-ruby-gitlab>=0:textproc/rubygem-opensearch-ruby-gitlab \
	rubygem-bigdecimal-gitlab>=3.3.1<4:math/rubygem-bigdecimal-gitlab \
	rubygem-freezolite>=0.6<1:devel/rubygem-freezolite

BUILD_DEPENDS=	gem:devel/ruby-gems \
	${MY_DEPENDS} \
	rspack-binding=${RSPACK_VERSION}:www/rspack-binding

RUN_DEPENDS=	gmake>=4.4.1:devel/gmake \
	${MY_DEPENDS}

FLAVORS=	ce ee
FLAVOR?=	${FLAVORS:[1]}

USES=		cpe nodejs:build python:run ruby shebangfix
CPE_PRODUCT=	gitlab

USE_GITLAB=	yes
GL_ACCOUNT=	gitlab-org
.if ${FLAVOR:U} == ee
GL_PROJECT=	gitlab
.else # ce
GL_PROJECT=	gitlab-foss
.endif

# Yarn 4 (Berry) release matching the packageManager field of package.json.
# The release file ships inside the yarn-offline-cache distfile, so the build
# needs no corepack and no network access.
YARN_VERSION= 4.18.1

# @rspack/binding version pinned by the flavor's package.json. The native
# FreeBSD binding (www/rspack-binding) is ABI-coupled to @rspack/core, so
# this must match it exactly - bump both when package.json moves.
RSPACK_VERSION= 2.3.4

# Yarn offline cache distfile: yarn ${YARN_VERSION} release, the project-local
# .yarn/cache mirror and a yarn.lock/.yarnrc.yml regenerated for the patched
# package.json. Shared by the ce and ee flavors. Not auto-extracted
# (EXTRACT_ONLY); do-install unpacks it into ${WRKSRC}.
# Regenerate with "make make-yarn-cache" (see below); the generated archive
# is uploaded to the maintainer's freefall public_distfiles, mirrored by the
# distcache local-distfiles sites - add that LOCAL mirror so a fresh poudriere
# can fetch it (the gitlab.com archive site carries no such generated file;
# the :yarn modifier keeps the fetch from probing it there and keeps the
# upstream tarball from probing these LOCAL mirrors).
MASTER_SITES+=	LOCAL/mfechner/gitlab/:yarn
DISTFILES+=	yarn-offline-cache-${GITLAB_VERSION}.tar.xz:yarn
# EXTRACT_SUFX is .tar.gz here but the GitLab distfile is .tar.bz2, so select
# the distfile that is actually extracted by name.
EXTRACT_ONLY=	${DISTFILES:M*.tar.bz2}

USE_RC_SUBR=	gitlab

SHEBANG_FILES=	scripts/aigw-tagging.sh \
		scripts/build_assets_image \
		scripts/build_qa_image \
		scripts/compile_assets \
		scripts/db_tasks \
		scripts/rails-update-bisect \
		scripts/frontend/codemods/vuex-to-pinia/migrate.sh \
		scripts/frontend/execute-on-staged-files.sh \
		scripts/frontend/start_storybook.sh \
		scripts/validate-monorepo-gem \
		.lefthook/gitleaks.sh \
		.lefthook/pre-push/merge_conflicts \
		qa/bin/test \
		vendor/gems/sidekiq/scripts/update-sidekiq.sh

CONFLICTS_INSTALL=	gitolite \
			gitolite2 \
			gogs \
			gitea \
			gitosis

# We install the CE and EE flavor in the same directory
WWWDIR=		${PREFIX}/www/gitlab
NO_ARCH=	yes
NO_BUILD=	yes

USERS=	git
GROUPS=	git

OPTIONS_DEFINE=			KERBEROS
OPTIONS_DEFAULT=		KERBEROS

KERBEROS_BUILD_DEPENDS=		rubygem-timfel-krb5-auth>=0.8<1:security/rubygem-timfel-krb5
KERBEROS_RUN_DEPENDS=		rubygem-timfel-krb5-auth>=0.8<1:security/rubygem-timfel-krb5
KERBEROS_EXTRA_PATCHES_OFF=	${FILESDIR}/extra-patch-Gemfile-kerberos-off

post-patch:
	${REINPLACE_CMD} -e "s|%%PREFIX%%|${PREFIX}|" -e "s|%%LOCALBASE%%|${LOCALBASE}|" -e "s|%%WWWDIR%%|${WWWDIR}|" ${WRKSRC}/config/gitlab.yml.example \
		${WRKSRC}/config/puma.rb.example \
		${WRKSRC}/lib/support/nginx/gitlab \
		${WRKSRC}/lib/support/nginx/gitlab-ssl
	# Remove symlink a create a file with content
	${RM} ${WRKSRC}/GITLAB_WORKHORSE_VERSION
	${ECHO} ${PORTVERSION} > ${WRKSRC}/GITLAB_WORKHORSE_VERSION
	# Correct link for pipeline secret scanning tool (only the files that
	# actually contain the path; a blanket glob makes poudriere's QA warn
	# about every other Jobs template)
	(cd ${WRKSRC} && for f in $$(grep -rl '/analyzer run' lib/gitlab/ci/templates/); do \
		${REINPLACE_CMD} -e 's|/analyzer run|/usr/local/bin/analyzer run|g' $$f; done)

do-install:
	${CP} ${WRKSRC}/config/database.yml.postgresql ${WRKSRC}/config/database.yml.sample
	# TODO: Vendored gems are installing binaries not into STAGEDIR, this needs to be fixed.
	# As intermediate solution, the binaries are not disabled by patches
	#(cd ${WRKSRC} && ${RM} Gemfile.lock && bundle config set path ${STAGEDIR}${PREFIX}/lib/ruby/gems/${RUBY_VER} && ${WRK_ENV} ${GEM_ENV} bundle install --local)
	(cd ${WRKSRC} && bundle config set --local bin .bin)
	# should skip development and test, but does not work
	#(cd ${WRKSRC} && bundle config set --local without development test)
	#(cd ${WRKSRC} && cat .bundle/config)
	(cd ${WRKSRC} && ${RM} Gemfile.lock && ${WRK_ENV} ${GEM_ENV} bundle install --local)
	(cd ${WRKSRC} && bundle binstubs --all)
	${RM} -R ${WRKSRC}/workhorse
	# remove vendored sidekiq gem as it breaks gitlab 17.1.0 for FreeBSD
	# See also: https://gitlab.com/gitlab-org/gitlab/-/issues/468435
	#${RM} -R ${WRKSRC}/vendor/gems/sidekiq-7.1.6
	${FIND} ${WRKSRC} -name '*.orig' -delete
	${FIND} ${WRKSRC} -name '*.bak' -delete
	${FIND} ${WRKSRC} -name '*.gitkeep' -delete
	${FIND} ${WRKSRC} -name '*.gitignore' -delete
	${FIND} ${WRKSRC} -name "Gemfile.lock" -delete
	${MV} ${WRKSRC}/config/initializers/relative_url.rb.sample ${WRKSRC}/config/initializers/relative_url.rb.example
	# get files for workdir with: find . -name "*.example" | sort
	${MV} ${WRKSRC}/config/cable.yml.example ${WRKSRC}/config/cable.yml.sample
	${MV} ${WRKSRC}/config/gitlab.yml.example ${WRKSRC}/config/gitlab.yml.sample
	${MV} ${WRKSRC}/config/initializers/devise_password_length.rb.example ${WRKSRC}/config/initializers/devise_password_length.rb.sample
	${MV} ${WRKSRC}/config/puma.rb.example ${WRKSRC}/config/puma.rb.sample
	${MV} ${WRKSRC}/config/redis.yml.example ${WRKSRC}/config/redis.yml.sample
	${MV} ${WRKSRC}/config/resque.yml.example ${WRKSRC}/config/resque.yml.sample
	${MV} ${WRKSRC}/config/secrets.yml.example ${WRKSRC}/config/secrets.yml.sample
	${MV} ${WRKSRC}/config/session_store.yml.example ${WRKSRC}/config/session_store.yml.sample
	${MV} ${WRKSRC}/config/sidekiq.yml.example ${WRKSRC}/config/sidekiq.yml.sample
	${MV} ${WRKSRC}/lib/support/nginx/gitlab ${WRKSRC}/lib/support/nginx/gitlab.sample
	${MV} ${WRKSRC}/lib/support/nginx/gitlab-ssl ${WRKSRC}/lib/support/nginx/gitlab-ssl.sample
	${MV} ${WRKSRC}/public/robots.txt ${WRKSRC}/public/robots.txt.sample
	# The yarn-offline-cache distfile carries the yarn ${YARN_VERSION} release,
	# the .yarn/cache mirror and a yarn.lock/.yarnrc.yml matching the patched
	# package.json. Unpack it into ${WRKSRC} and install from the cache only
	# (no network in the poudriere build phase), then run the standard asset
	# compilation.
	${TAR} -C ${WRKSRC} -xJf ${DISTDIR}/yarn-offline-cache-${GITLAB_VERSION}.tar.xz
	${MV} ${WRKSRC}/yarn-${YARN_VERSION}.cjs ${WRKDIR}/yarn-${YARN_VERSION}.cjs
	# The tarball ships no yarn binary and the port has no system yarn dep
	# (node is build-only), so put the distfile's yarn release on PATH as
	# "yarn" for this port only: both our install and the rake task's
	# "yarn build" then use yarn ${YARN_VERSION}.
	${MKDIR} -p ${WRKDIR}/yarnbin
	${ECHO} '#!/bin/sh' > ${WRKDIR}/yarnbin/yarn
	${ECHO} 'exec ${LOCALBASE}/bin/node ${WRKDIR}/yarn-${YARN_VERSION}.cjs "$$@"' >> ${WRKDIR}/yarnbin/yarn
	${CHMOD} 0555 ${WRKDIR}/yarnbin/yarn
	# gitlab:assets:compile boots the Rails app, which needs live config files
	(cd ${WRKSRC} && ${CP} config/gitlab.yml.sample config/gitlab.yml && \
	    ${CP} config/database.yml.sample config/database.yml)
	# Rails boot runs the gitlab_shell_secret_token initializer, which links
	# the secret into gitlab_shell.path.  With the sample config that is the
	# real ${PREFIX}/share/gitlab-shell inside the jail - a staging violation.
	# Point the throwaway gitlab.yml (removed again after compilation) at a
	# worktree dir instead; the production section only (test section keeps
	# its tmp/tests path).
	${MKDIR} -p ${WRKDIR}/gitlab-shell
	${REINPLACE_CMD} -e "s|^    path: .*share/gitlab-shell.*|    path: ${WRKDIR}/gitlab-shell/|" ${WRKSRC}/config/gitlab.yml
	# ${WRK_ENV} is required: it sets HOME=${WRKDIR}.  Without it a
	# poudriere BUILD_AS_NON_ROOT build runs yarn as nobody with
	# HOME=/nonexistent, and yarn fails with EACCES creating
	# $HOME/.yarn/berry (PR 302414).  PATH must follow ${WRK_ENV}:
	# it carries its own PATH which would shadow the yarn shim.
	(cd ${WRKSRC} && ${WRK_ENV} \
	    PATH=${WRKDIR}/yarnbin:${PATH} \
	    YARN_ENABLE_NETWORK=0 YARN_ENABLE_GLOBAL_CACHE=0 \
	    yarn install --immutable)
	# @rspack/binding ships no native FreeBSD binary, so without this npm
	# falls back to @rspack/binding-wasm32-wasi: its allocator is linked
	# with a fixed 2 GiB pool (memory.grow disabled at link time) and the
	# ee module graph does not fit under that cap (ce does). Drop the
	# native binding from www/rspack-binding into the exact path that
	# binding.js probes first.
	${CP} ${LOCALBASE}/lib/node_modules/@rspack/binding/rspack.freebsd-x64.node \
		${WRKSRC}/node_modules/@rspack/binding/
	# FreeBSD's rtld gives dynamically loaded modules a small fixed static
	# TLS pool (ld_static_tls_extra); the native rspack .node (a Rust cdylib
	# with thread_locals) exceeds the default and fails to dlopen with
	# "No space available for static Thread Local Storage" without it.
	# Exported so the rake task's yarn -> node children inherit it.
	# PATH must be assigned LAST: ${WRK_ENV} carries its own PATH which
	# would otherwise shadow the yarn shim (global yarn 1 wins, and the
	# packageManager field rejects it).
	(cd ${WRKSRC} && RAILS_ENV=production NODE_ENV=production LD_STATIC_TLS_EXTRA=65536 \
	    ${WRK_ENV} ${GEM_ENV} \
	    PATH=${WRKDIR}/yarnbin:${PATH} \
	    bundle exec rake gitlab:assets:compile)
	# Ship the hash of the compiled assets: its only consumer is a MANUAL
	# "rake gitlab:assets:compile" (the start path never computes it).  The
	# rc script regenerates Gemfile.lock on every start against the installed
	# gems (same resolution as the build-time "bundle exec" above), so a
	# matching hash makes such a run skip the wipe + "yarn build"
	# (node_modules is not shipped).  After a gem bump the regenerated lock
	# can change the hash; such a run then fails safely (root-owned assets,
	# no yarn/node at runtime).
	(cd ${WRKSRC} && ${LOCALBASE}/bin/ruby scripts/lib/assets_sha.rb > cached-assets-hash.txt)
	# config/secrets.yml is generated by the Rails boot during the rake
	# task (generated keys must not ship in the package)
	${RM} ${WRKSRC}/config/gitlab.yml ${WRKSRC}/config/database.yml ${WRKSRC}/config/secrets.yml
	# Remove build-only artifacts before staging
	${RM} -r ${WRKSRC}/node_modules ${WRKSRC}/.yarn
	${RM} -f ${WRKSRC}/log/*
	${RM} -r ${WRKSRC}/tmp/cache
	${MKDIR} ${STAGEDIR}${WWWDIR}/app/assets/builds
	${MKDIR} ${STAGEDIR}${WWWDIR}/app/assets/javascripts/lib/utils/path_helpers
	${MKDIR} ${STAGEDIR}${WWWDIR}/config/helpers/tailwind
	${MKDIR} ${STAGEDIR}${WWWDIR}/public/assets
	${MKDIR} ${STAGEDIR}${WWWDIR}/public/uploads
	${MKDIR} ${STAGEDIR}${WWWDIR}/tmp/cache
	${MKDIR} ${STAGEDIR}${WWWDIR}/tmp/sessions
	${MKDIR} ${STAGEDIR}${WWWDIR}/tmp/backups
	${MKDIR} ${STAGEDIR}${WWWDIR}/tmp/sockets/private/internal
	${MKDIR} ${STAGEDIR}${WWWDIR}/shared/external-diffs
	${MKDIR} ${STAGEDIR}${WWWDIR}/shared/tmp
	${MKDIR} ${STAGEDIR}${WWWDIR}/shared/artifacts/tmp/work
	${MKDIR} ${STAGEDIR}${WWWDIR}/vendor/assets/stylesheets
	${MKDIR} ${STAGEDIR}${WWWDIR}/workhorse/changelogs/unreleased
	# Skip file having an executable bit
	(cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR} "-not ( -type f -perm -a=x )")
	# now copy all files having an execution bit and preserve to x bit (this fixes some issues we saw)
	(cd ${WRKSRC} && ${COPYTREE_BIN} . ${STAGEDIR}${WWWDIR} "-type f -perm -a=x")

post-install:
	# precompiled assets are immutable artifacts: root-owned (files via the
	# plist rule below, public/assets/ via the @dir) so the git runtime user
	# can neither modify nor unlink them - note unlink only needs write on
	# the parent dir, so the dir must be root-owned too. Unlisted subdirs
	# are auto-created by pkg as root:<parent group> (observed on pkg 2.x),
	# i.e. root:root under our root:root public/assets. A doomed runtime
	# gitlab:assets:compile then fails safely instead of wiping the dir.
	${FIND} -s ${STAGEDIR}${WWWDIR} -not -type d | ${SORT} | \
		${SED} -e 's#^${STAGEDIR}${PREFIX}/##' | \
		${SED} -E -e '/sample$$/ s#^#@sample #; \
		/secrets.yml.sample$$/ s#^@sample #@sample(git,www,0600) #; \
		/database.yml.sample$$/ s#^@sample #@sample(git,www,0600) #; \
		/public\/assets\// s#^#@(root,) #; \
		s#${WWWDIR_REL}/bin#@(git,,544) ${WWWDIR_REL}/bin#; \
		/db\/schema.rb$$|gitlab.po$$|gitlab.pot$$|gitlab.po.time_stamp$$|locale\/index.js$$/ s#^#@(git,,) #;' >> ${TMPPLIST}
	@${ECHO_CMD} "@owner git" >> ${TMPPLIST}
	@${ECHO_CMD} "@group www" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(git,git) ${WWWDIR_REL}/" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/app/assets/builds/" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/app/assets/images/auth_buttons/" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/app/assets/javascripts/lib/utils/path_helpers/" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/app/assets/javascripts/locale/" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/app/assets/javascripts/pipeline_wizard/templates/" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(git,git,554) ${WWWDIR_REL}/bin" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/config" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(git,git,755) ${WWWDIR_REL}/config/helpers/tailwind" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/builds" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/doc-locale/fr-fr/.vale/locale_rules" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/doc-locale/ko-kr/.vale/locale_rules" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(git,git,750) ${WWWDIR_REL}/gems/gitlab-backup-cli/tmp" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/lib/assets" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/bg" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/de" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/eo" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/es" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/fil_PH" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/fr" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/id_ID" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/it" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/ja" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/ko" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/nl_NL" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/pl_PL" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/pt_BR" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/ru" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/tr_TR" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/uk" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/zh_CN" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/zh_HK" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/locale/zh_TW" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,744) ${WWWDIR_REL}/log" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/public" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(root,root,755) ${WWWDIR_REL}/public/assets" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/public/uploads" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/qa/specs/features/api/2_plan" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/qa/specs/features/api/4_verify" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/qa/specs/features/api/5_package" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/qa/specs/features/api/8_monitor" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/qa/specs/features/browser_ui/5_package" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/qa/specs/features/browser_ui/8_monitor" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/qa/tmp" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/spec/contracts/consumer/external" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/spec/support/gitlab-git-test.git/refs/heads" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir ${WWWDIR_REL}/spec/support/gitlab-git-test.git/refs/tags" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/shared" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/artifacts" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/artifacts/tmp" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/artifacts/tmp/work" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/ci_secure_files" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/shared/packages" >> ${TMPPLIST}
	@${ECHO_CMD} "@group gitlab-pages" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/shared/pages" >> ${TMPPLIST}
	@${ECHO_CMD} "@group www" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/terraform_state" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/external-diffs" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/tmp" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/lfs-objects" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,700) ${WWWDIR_REL}/shared/registry" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/backups" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/cache" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/feature_flags" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/pids" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/prometheus_multiproc_dir" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/prometheus_multiproc_dir/puma" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/prometheus_multiproc_dir/sidekiq" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/prometheus_multiproc_dir/unicorn" >> ${TMPPLIST}
	#@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/run" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/sessions" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/sockets" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/sockets/private" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/tmp/sockets/private/internal" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/vendor" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/vendor/assets" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/vendor/assets/stylesheets" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,770) ${WWWDIR_REL}/workhorse/changelogs/unreleased" >> ${TMPPLIST}
.if ${FLAVOR:U} == ee
	# Gitlab-ee version
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/ee/spec/contracts/consumer/external" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/qa/qa/specs/features/ee/api/4_verify" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/qa/qa/specs/features/ee/api/5_package" >> ${TMPPLIST}
	@${ECHO_CMD} "@dir(,,755) ${WWWDIR_REL}/qa/qa/specs/features/ee/api/8_monitor" >> ${TMPPLIST}
.endif

.if !defined(_GITLAB_MAKESUM_GUARD)
makesum:
	${MAKE} -D_GITLAB_MAKESUM_GUARD makesum DISTINFO_FILE=${.CURDIR}/distinfo FLAVOR=ce
	${MAKE} -D_GITLAB_MAKESUM_GUARD makesum DISTINFO_FILE=${.CURDIR}/distinfo.ee FLAVOR=ee
	${CAT} ${.CURDIR}/distinfo.ee >> ${.CURDIR}/distinfo
	${RM} ${.CURDIR}/distinfo.ee
	(cd ../../devel/gitaly && ${MAKE} makesum)
	(cd ../../net/gitlab-agent && ${MAKE} makesum)
	(cd ../../www/gitlab-pages && ${MAKE} makesum)
	(cd ../../www/gitlab-workhorse && ${MAKE} makesum)
	(cd ../../net/rubygem-gitlab-kas-grpc && ${MAKE} makesum)
	(cd ../../www/rubygem-rails-gitlab && ${MAKE} makesum)
	(cd ../../www/rubygem-actioncable-gitlab && ${MAKE} makesum)
	(cd ../../mail/rubygem-actionmailbox-gitlab && ${MAKE} makesum)
	(cd ../../mail/rubygem-actionmailer-gitlab && ${MAKE} makesum)
	(cd ../../www/rubygem-actionpack-gitlab && ${MAKE} makesum)
	(cd ../../textproc/rubygem-actiontext-gitlab && ${MAKE} makesum)
	(cd ../../devel/rubygem-actionview-gitlab && ${MAKE} makesum)
	(cd ../../devel/rubygem-activejob-gitlab && ${MAKE} makesum)
	(cd ../../databases/rubygem-activemodel-gitlab && ${MAKE} makesum)
	(cd ../../databases/rubygem-activerecord-gitlab && ${MAKE} makesum)
	(cd ../../net/rubygem-activestorage-gitlab && ${MAKE} makesum)
	(cd ../../devel/rubygem-activesupport-gitlab && ${MAKE} makesum)
	(cd ../../www/rubygem-railties-gitlab && ${MAKE} makesum)

.endif

.include "${.CURDIR}/Makefile.common"

# (for maintainer) helper target to regenerate the yarn-offline-cache
# distfile. It needs network access, so run it on a machine with internet
# (not inside poudriere) and www/node26 installed.  The distfile is shared
# by the flavors; the ce/ee dependency sets must stay identical.
# After regenerating, update the checksums:
#   make clean
#   make make-yarn-cache
#   # copy to distfiles/ and upload to freefall (see the printed lines)
#   make makesum
make-yarn-cache: patch
	@cd ${WRKDIR} && ${RM} -rf yarn-cli-${YARN_VERSION}.tgz package yarn-${YARN_VERSION}.cjs
	# Fetch the yarn release from the npm registry (@yarnpkg/cli is the same
	# package corepack uses; repo.yarnpkg.com 404s for recent versions)
	@${FETCH_CMD} -o ${WRKDIR}/yarn-cli-${YARN_VERSION}.tgz \
		https://registry.npmjs.org/@yarnpkg/cli/-/cli-${YARN_VERSION}.tgz
	@${TAR} -xzf ${WRKDIR}/yarn-cli-${YARN_VERSION}.tgz -C ${WRKDIR}
	@${MV} ${WRKDIR}/package/bin/yarn.js ${WRKDIR}/yarn-${YARN_VERSION}.cjs
	@cd ${WRKDIR} && ${RM} -r package
	# Verify the release against the packageManager pin in package.json
	@(cd ${WRKDIR} && \
		test "$$(openssl dgst -sha512 yarn-${YARN_VERSION}.cjs | ${AWK} '{print $$NF}')" = \
		"$$(${GREP} -o 'sha512\.[0-9a-f]*' ${WRKSRC}/package.json | ${HEAD} -n 1 | ${CUT} -d. -f2)" \
		|| { ${ECHO_CMD} "ERROR: yarn ${YARN_VERSION} release does not match the packageManager pin in package.json"; exit 1; })
	# Same yarn-on-PATH shim as do-install; the mutable install fills the
	# .yarn/cache mirror and regenerates yarn.lock for the patched
	# package.json
	@${MKDIR} -p ${WRKDIR}/yarnbin
	@${ECHO} '#!/bin/sh' > ${WRKDIR}/yarnbin/yarn
	@${ECHO} 'exec ${LOCALBASE}/bin/node ${WRKDIR}/yarn-${YARN_VERSION}.cjs "$$@"' >> ${WRKDIR}/yarnbin/yarn
	@${CHMOD} 0555 ${WRKDIR}/yarnbin/yarn
	@cd ${WRKSRC} && PATH=${WRKDIR}/yarnbin:${PATH} yarn install
	# Assemble the distfile in the layout do-install unpacks (yarn release,
	# yarn.lock, .yarnrc.yml and .yarn/cache at the tar root;
	# install-state.gz is machine-local and excluded).  xz-ing the ~530MB
	# cache takes a few minutes.
	@cd ${WRKDIR} \
		&& ${CP} ${WRKDIR}/yarn-${YARN_VERSION}.cjs ${WRKSRC}/yarn-${YARN_VERSION}.cjs \
		&& ${TAR} -c -J -f yarn-offline-cache-${GITLAB_VERSION}.tar.xz \
			-C ${WRKSRC} --exclude install-state.gz \
			./yarn-${YARN_VERSION}.cjs ./yarn.lock ./.yarnrc.yml ./.yarn \
		&& ${ECHO} "Copy locally: cp ${WRKDIR}/yarn-offline-cache-${GITLAB_VERSION}.tar.xz ${.CURDIR}/../../distfiles/" \
		&& ${ECHO} "Please upload the file: scp ${WRKDIR}/yarn-offline-cache-${GITLAB_VERSION}.tar.xz mfechner@freefall.freebsd.org:public_distfiles/gitlab/"

.include <bsd.port.mk>
