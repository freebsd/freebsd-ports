PORTNAME=	fastmcp # should be updated together with fastmcp-slim
DISTVERSION=	4.2.8
CATEGORIES=	misc python # machine-learning
MASTER_SITES=	PYPI # no tarball
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Fast, Pythonic way to build MCP servers and clients
WWW=		https://gofastmcp.com/getting-started/welcome \
		https://github.com/jlowin/fastmcp

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>0:devel/py-hatchling@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}uv-dynamic-versioning>=0.7.0:devel/py-uv-dynamic-versioning@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiofile>=3.12.3:devel/py-aiofile@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}authlib>=1.6.11:security/py-authlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}certifi>0:security/py-certifi@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}cyclopts>=4.0.0:devel/py-cyclopts@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}exceptiongroup>=1.2.2:devel/py-exceptiongroup@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}fastmcp-slim>=4.2.8:misc/py-fastmcp-slim@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}griffelib>=2.0.0:textproc/py-griffelib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}httpx2>=2.5.0:www/py-httpx2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}joserfc>=1.5.0:security/py-joserfc@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonref>=1.1.0:devel/py-jsonref@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonschema-path>=0.3.4:devel/py-jsonschema-path@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}mcp>=2.3.0:misc/py-mcp@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}openapi-pydantic>=0.6.0:devel/py-openapi-pydantic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-api>=1.28.0:devel/py-opentelemetry-api@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>=24.0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}py-key-value-aio>=0.4.4:devel/py-py-key-value-aio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyperclip>=1.9.0:devel/py-pyperclip@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-multipart>=0.0.26:www/py-python-multipart@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyyaml>=6.0:devel/py-pyyaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}starlette>=1.0.1:www/py-starlette@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}uncalled-for>=0.4.0:devel/py-uncalled-for@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}uvicorn>=0.35:www/py-uvicorn@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}watchfiles>=1.0.0:devel/py-watchfiles@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}websockets>=15.0.1:devel/py-websockets@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}aiofile>0:devel/py-aiofile@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}anthropic>=0.48.0:misc/py-anthropic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}azure-identity>=1.16.0:devel/py-azure-identity@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}dirty-equals>=0.9.0:devel/py-dirty-equals@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}fastapi>=0.115.12:www/py-fastapi@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}google-genai>=1.18.0:misc/py-google-genai@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}inline-snapshot>=0.27.2:devel/py-inline-snapshot@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ipython>=8.12.3:devel/ipython@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}openai>=1.102.0:misc/py-openai@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-exporter-otlp-proto-grpc>=1.39.0:devel/py-opentelemetry-exporter-otlp-proto-grpc@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}opentelemetry-sdk>=1.20.0:devel/py-opentelemetry-sdk@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}prefab-ui>=0.18.0:misc/py-prefab-ui@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}prek>=0.2.12:devel/py-prek@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}psutil>=7.0.0:sysutils/py-psutil@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydocket>=0.26.1:databases/py-pydocket@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyjwt>=2.12.0:www/py-pyjwt@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-asyncio>=1.2.0:devel/py-pytest-asyncio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-cov>0:devel/py-pytest-cov@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-env>0:devel/py-pytest-env@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-examples>=0.0.18:devel/py-pytest-examples@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-httpx>0:devel/py-pytest-httpx@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-retry>=1.7.0:devel/py-pytest-retry@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-timeout>=2.4.0:devel/py-pytest-timeout@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-xdist>=3.6.1:devel/py-pytest-xdist@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest>=8.3.3:devel/py-pytest@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ruff>=0.12.8:devel/py-ruff@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}ty>0:devel/py-ty@${PY_FLAVOR}

USES=		cpe python
USE_PYTHON=	autoplist concurrent pep517 pytest
CPE_VENDOR=	jlowin

MAKE_ENV+=	UV_DYNAMIC_VERSIONING_BYPASS=${DISTVERSION}

TEST_ARGS=	--disable-plugin-autoload \
		-p asyncio \
		-p env \
		-p timeout \
		-p pytest-retry \
		-p pytest_cov \
		-p pytest_httpx \
		-p examples \
		-p inline_snapshot \
		-p xdist \
		--timeout=120 \
		--continue-on-collection-errors \
		--deselect=tests/resources/test_file_resources.py::TestFileResource::test_missing_file_error \
		--deselect=tests/server/auth/test_ssrf_protection.py::TestSSRFSafeFetch::test_overall_timeout_bounds_dns_resolution \
		--deselect=tests/tasks/client/test_transparent_tasks.py::test_per_call_timeout_overrides_client_timeout \
		--ignore=tests/server/middleware/test_caching.py \
		--ignore=tests/client/sampling/handlers/test_anthropic_handler.py \
		--ignore=tests/client/test_sse.py \
		--ignore=tests/client/test_stdio.py \
		--ignore=tests/client/test_stdio_session_kwargs.py \
		--ignore=tests/client/transports/test_uv_transport.py \
		--ignore=tests/experimental/transforms/test_code_mode.py \
		--ignore=tests/pbt/test_webhook_signing.py \
		--ignore=tests/server/http/test_startup_imports.py \
		--ignore=tests/server/middleware/test_ping.py \
		--ignore=tests/server/providers/openapi/test_openapi_performance.py \
		--ignore=tests/server/providers/openapi/test_performance_comparison.py \
		--ignore=tests/server/transforms/test_search_regex.py \
		--ignore=tests/tasks/server/test_task_catalog_transforms.py \
		--ignore=tests/test_no_legacy_httpx.py \
		--ignore=tests/test_public_triage.py \
		--ignore=tests/tools/test_standalone_decorator.py \
		--ignore=tests/tools/test_tool_run_in_thread.py \
		--ignore=tests/tools/tool_transform/test_tool_transform.py \
		--ignore=tests/utilities/json_schema_type/test_generated_classes.py
TEST_ENV=	${MAKE_ENV} \
		PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}:${WRKSRC}/fastmcp_events:${WRKSRC}/fastmcp_remote:${WRKSRC}/fastmcp_tasks \
		PATH=${WRKSRC}:${PATH}
BINARY_ALIAS=	python=${PYTHON_CMD}

NO_ARCH=	yes

# tests as of 4.2.8: 12012 passed, 28 skipped, 3 deselected, 16 xfailed, 141 warnings

.include <bsd.port.mk>
