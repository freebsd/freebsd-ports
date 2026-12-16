PORTNAME=	langchain-aws
DISTVERSION=	1.10.2
CATEGORIES=	misc python # machine-learning
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	${PORTNAME:S/-/_/}-${PORTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	LangChain: Integration package connecting AWS and LangChain
WWW=		https://docs.langchain.com/oss/python/integrations/providers/aws \
		https://github.com/langchain-ai/langchain-aws

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>0:devel/py-hatchling@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}boto3>=1.43.64:www/py-boto3@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langchain-core>=1.9.1:misc/py-langchain-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=1.0.0:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydantic2>=2.10.6:devel/py-pydantic2@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}anthropic>0:misc/py-anthropic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langchain>=1.4.0:misc/py-langchain@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langchain-anthropic>=1.7.1:misc/py-langchain-anthropic@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langchain-tests>=1.1.3:misc/py-langchain-tests@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langgraph-checkpoint>=4.2.0:misc/py-langgraph-checkpoint@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-asyncio>=0.20:devel/py-pytest-asyncio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-recording>0:devel/py-pytest-recording@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-watcher>=0.4.3:devel/py-pytest-watcher@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-xdist>=3.8.0:devel/py-pytest-xdist@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}syrupy>=4.9.1:devel/py-syrupy@${PY_FLAVOR}

USES=		python
USE_PYTHON=	pep517 autoplist pytest

NO_ARCH=	yes

TEST_WRKSRC=	${WRKSRC}/tests/unit_tests
# botocore version drift and optional aws_bedrock_token_generator tests fail
# in the package build environment; bedrock-agentcore is not packaged.
TEST_ARGS=	--disable-plugin-autoload \
		-p pytest_asyncio.plugin \
		-p pytest_benchmark.plugin \
		-p pytest_recording.plugin \
		-p syrupy \
		--ignore=middleware/test_agentcore_payments_checkout.py \
		--deselect=tests/unit_tests/chat_models/test_bedrock_converse.py::test__bedrock_content_block_keys_match_botocore \
		--deselect=tests/unit_tests/chat_models/test_openai.py::test_installed_provider_mints_token_when_called \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_mandatory_failure_raises \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_default_chain_when_unresolvable \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_caps_ttl_to_cred_lifetime \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_async_call \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_refreshes_when_near_expiry \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_advisory_failure_keeps_token \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_profile_resolution \
		--deselect=tests/unit_tests/test_utils.py::test_bedrock_api_key_provider_generates_and_caches

# tests as of 1.10.2: 1624 passed, 6 skipped, 10 deselected, 5 warnings

.include <bsd.port.mk>
