PORTNAME=	langchain
DISTVERSION=	1.5.3
CATEGORIES=	misc python # machine-learning
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	LangChain: Building applications with LLMs through composability
WWW=		https://python.langchain.com/docs/introduction/ \
		https://github.com/langchain-ai/langchain

LICENSE=	MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>0:devel/py-hatchling@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}langchain-core>=1.8.0:misc/py-langchain-core@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langgraph>=1.2.16:misc/py-langgraph@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pydantic2>=2.7.4:devel/py-pydantic2@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}blockbuster>=1.5.26:devel/py-blockbuster@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langchain-openai>=1.6.0:misc/py-langchain-openai@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}langchain-tests>=1.1.9:misc/py-langchain-tests@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-asyncio>=1.3.0:devel/py-pytest-asyncio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-benchmark>=5.1.0:devel/py-pytest-benchmark@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-cov>=4.0.0:devel/py-pytest-cov@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-mock>=3.10.0:devel/py-pytest-mock@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-socket>=0.6.0:devel/py-pytest-socket@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-watcher>=0.2.6:devel/py-pytest-watcher@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pytest-xdist>=3.6.1:devel/py-pytest-xdist@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}syrupy>=5.0.0:devel/py-syrupy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}toml>=0.10.2:textproc/py-toml@${PY_FLAVOR}

USES=		cpe python
USE_PYTHON=	pep517 autoplist pytest

NO_ARCH=	yes

TEST_ENV=	${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}
# Integration tests and shell-tool tests require network/API keys or a
# full shell environment that is not available during package builds.
# The deselected graph snapshot tests fail because current langgraph renders
# extra tool annotations in its mermaid output.
TEST_ARGS=	--disable-plugin-autoload \
		-p pytest_asyncio.plugin \
		-p pytest_benchmark.plugin \
		-p pytest_mock \
		-p pytest_recording.plugin \
		-p pytest_socket \
		-p syrupy \
		--asyncio-mode=auto \
		--ignore=${WRKSRC}/tests/integration_tests \
		--ignore=${WRKSRC}/tests/unit_tests/agents/middleware/implementations/test_shell_tool.py \
		--ignore=${WRKSRC}/tests/unit_tests/mcp \
		--ignore=${WRKSRC}/tests/unit_tests/test_imports.py \
		--ignore=${WRKSRC}/tests/unit_tests/test_pytest_config.py \
		--deselect=tests/unit_tests/agents/middleware/implementations/test_tool_emulator.py::TestLLMToolEmulatorModelConfiguration::test_default_model_deprecated_and_missing_langchain_anthropic_raises_clear_error \
		--deselect=tests/unit_tests/agents/middleware/core/test_framework.py::test_create_agent_jump \
		--deselect=tests/unit_tests/agents/middleware/core/test_framework.py::test_simple_agent_graph \
		--deselect=tests/unit_tests/agents/middleware/core/test_framework.py::test_agent_graph_with_jump_to_end_as_after_agent \
		--deselect=tests/unit_tests/agents/test_return_direct_graph.py \
		--deselect=tests/unit_tests/chat_models/test_chat_models.py::test_init_missing_dep \
		--snapshot-warn-unused

# tests as of 1.5.3: 1217 passed, 12 skipped, 8 deselected, 14 warnings

.include <bsd.port.mk>
