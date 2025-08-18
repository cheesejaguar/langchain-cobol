# Makefile for LangChain COBOL Edition
# "Building AI with Make, because that's how we've always done it"

# Compiler settings
COBC = cobc
CC = gcc
COBFLAGS = -free -x -Wall
CFLAGS = -Wall -fPIC -shared
LDFLAGS = -lcurl -ljson-c

# Directories (structured like it's 1980)
CORE_DIR = core
ADAPTERS_DIR = adapters
AGENTS_DIR = agents
TOOLS_DIR = tools
C_DIR = c
TESTS_DIR = tests
EXAMPLES_DIR = examples
BUILD_DIR = build
LIB_DIR = lib

# Colors for output (your terminal is modern even if your code isn't)
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[1;33m
BLUE = \033[0;34m
NC = \033[0m # No Color

# Default target
.PHONY: all
all: banner build

# Banner because every good Makefile needs ASCII art
.PHONY: banner
banner:
	@echo "$(BLUE)"
	@echo "╔═══════════════════════════════════════════════════════════╗"
	@echo "║          LangChain COBOL Edition Build System             ║"
	@echo "║   'Compiling the future with technology from the past'    ║"
	@echo "╚═══════════════════════════════════════════════════════════╝"
	@echo "$(NC)"

# Help target - explains what each target does
.PHONY: help
help:
	@echo "$(GREEN)Available targets:$(NC)"
	@echo "  $(YELLOW)all$(NC)       - Build everything (C bridges and COBOL programs)"
	@echo "  $(YELLOW)build$(NC)     - Build all components"
	@echo "  $(YELLOW)bridges$(NC)   - Build C bridge libraries (HTTP and JSON)"
	@echo "  $(YELLOW)core$(NC)      - Build core COBOL modules"
	@echo "  $(YELLOW)adapters$(NC)  - Build adapter modules"
	@echo "  $(YELLOW)agents$(NC)    - Build agent implementations"
	@echo "  $(YELLOW)tools$(NC)     - Build tool modules"
	@echo "  $(YELLOW)examples$(NC)  - Build example programs"
	@echo "  $(YELLOW)test$(NC)      - Run all tests"
	@echo "  $(YELLOW)clean$(NC)     - Clean build artifacts"
	@echo "  $(YELLOW)lint$(NC)      - Check COBOL code style (limited)"
	@echo "  $(YELLOW)install$(NC)   - Install to system (requires sudo)"
	@echo ""
	@echo "$(BLUE)Environment variables:$(NC)"
	@echo "  LLM_API_KEY    - Your OpenAI API key"
	@echo "  LLM_MODEL      - Model to use (default: gpt-4)"
	@echo "  LLM_API_BASE   - API base URL (default: OpenAI)"

# Create necessary directories
.PHONY: dirs
dirs:
	@echo "$(BLUE)Creating build directories...$(NC)"
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(LIB_DIR)

# Build C bridges
.PHONY: bridges
bridges: dirs
	@echo "$(GREEN)Building C bridge libraries...$(NC)"
	@echo "  Building HTTP bridge..."
	$(CC) $(CFLAGS) -o $(LIB_DIR)/libhttp_bridge.so $(C_DIR)/http_bridge.c $(LDFLAGS)
	@echo "  Building JSON bridge..."
	$(CC) $(CFLAGS) -o $(LIB_DIR)/libjson_bridge.so $(C_DIR)/json_bridge.c $(LDFLAGS)
	@echo "$(GREEN)✓ C bridges built successfully$(NC)"

# Build core COBOL modules
.PHONY: core
core: dirs bridges
	@echo "$(GREEN)Building core COBOL modules...$(NC)"
	@echo "  Compiling PROMPT-TEMPLATE..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/prompt-template $(CORE_DIR)/prompt_template.cob -L$(LIB_DIR) -lhttp_bridge -ljson_bridge
	@echo "  Compiling MEMORY-BUFFER..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/memory-buffer $(CORE_DIR)/memory_buffer.cob
	@echo "  Compiling MEMORY-KEYVAL..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/memory-keyval $(CORE_DIR)/memory_keyval.cob
	@echo "  Compiling CHAIN-EXECUTOR..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/chain-executor $(CORE_DIR)/chain_executor.cob -L$(LIB_DIR) -lhttp_bridge -ljson_bridge
	@echo "  Compiling TOOL-REGISTRY..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/tool-registry $(CORE_DIR)/tool_registry.cob
	@echo "  Compiling CALLBACKS..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/callbacks $(CORE_DIR)/callbacks.cob
	@echo "$(GREEN)✓ Core modules built successfully$(NC)"

# Build adapters
.PHONY: adapters
adapters: dirs bridges
	@echo "$(GREEN)Building adapter modules...$(NC)"
	@echo "  Compiling HTTP-LLM adapter..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/http-llm $(ADAPTERS_DIR)/http_llm.cob -L$(LIB_DIR) -lhttp_bridge -ljson_bridge
	@echo "$(GREEN)✓ Adapters built successfully$(NC)"

# Build agents
.PHONY: agents
agents: dirs core adapters
	@echo "$(GREEN)Building agent modules...$(NC)"
	@echo "  Compiling REACT-AGENT..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/react-agent $(AGENTS_DIR)/react_agent.cob
	@echo "$(GREEN)✓ Agents built successfully$(NC)"

# Build tools
.PHONY: tools
tools: dirs
	@echo "$(GREEN)Building tool modules...$(NC)"
	@echo "  Compiling CALCULATOR-TOOL..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/calculator-tool $(TOOLS_DIR)/calculator_tool.cob
	@echo "  Compiling TIME-TOOL..."
	$(COBC) $(COBFLAGS) -o $(BUILD_DIR)/time-tool $(TOOLS_DIR)/time_tool.cob
	@echo "$(GREEN)✓ Tools built successfully$(NC)"

# Build examples
.PHONY: examples
examples: build
	@echo "$(GREEN)Building example programs...$(NC)"
	@echo "  Building 01_echo_chain..."
	$(COBC) $(COBFLAGS) -o $(EXAMPLES_DIR)/01_echo_chain/echo_chain $(EXAMPLES_DIR)/01_echo_chain/echo_chain.cob -L$(LIB_DIR) -lhttp_bridge -ljson_bridge
	@echo "  Building 02_qa_chain..."
	$(COBC) $(COBFLAGS) -o $(EXAMPLES_DIR)/02_qa_chain/qa_chain $(EXAMPLES_DIR)/02_qa_chain/qa_chain.cob -L$(LIB_DIR) -lhttp_bridge -ljson_bridge
	@echo "  Building 03_tools_agent..."
	$(COBC) $(COBFLAGS) -o $(EXAMPLES_DIR)/03_tools_agent/tools_agent $(EXAMPLES_DIR)/03_tools_agent/tools_agent.cob -L$(LIB_DIR) -lhttp_bridge -ljson_bridge
	@echo "$(GREEN)✓ Examples built successfully$(NC)"

# Main build target
.PHONY: build
build: bridges core adapters agents tools
	@echo "$(GREEN)════════════════════════════════════════$(NC)"
	@echo "$(GREEN)✓ Build complete! Your mainframe is AI-ready.$(NC)"
	@echo "$(GREEN)════════════════════════════════════════$(NC)"

# Run tests
.PHONY: test
test: build
	@echo "$(BLUE)Running tests...$(NC)"
	@echo "$(YELLOW)Testing PROMPT-TEMPLATE...$(NC)"
	@$(TESTS_DIR)/test_prompt_template.sh
	@echo "$(YELLOW)Testing MEMORY-BUFFER...$(NC)"
	@$(TESTS_DIR)/test_memory_buffer.sh
	@echo "$(YELLOW)Testing CALCULATOR-TOOL...$(NC)"
	@$(TESTS_DIR)/test_calculator.sh
	@echo ""
	@echo "$(GREEN)════════════════════════════════════════$(NC)"
	@echo "$(GREEN)✓ All tests passed! COBOL AI is operational.$(NC)"
	@echo "$(GREEN)════════════════════════════════════════$(NC)"

# Clean build artifacts
.PHONY: clean
clean:
	@echo "$(YELLOW)Cleaning build artifacts...$(NC)"
	rm -rf $(BUILD_DIR)/*
	rm -rf $(LIB_DIR)/*
	rm -f $(EXAMPLES_DIR)/01_echo_chain/echo_chain
	rm -f $(EXAMPLES_DIR)/02_qa_chain/qa_chain
	rm -f $(EXAMPLES_DIR)/03_tools_agent/tools_agent
	@echo "$(GREEN)✓ Clean complete$(NC)"

# Lint COBOL code (basic checks)
.PHONY: lint
lint:
	@echo "$(BLUE)Checking COBOL code style...$(NC)"
	@echo "  Checking for tabs in COBOL files..."
	@! grep -l "	" $(CORE_DIR)/*.cob $(ADAPTERS_DIR)/*.cob $(AGENTS_DIR)/*.cob $(TOOLS_DIR)/*.cob 2>/dev/null || (echo "$(RED)✗ Found tabs in COBOL files (use spaces)$(NC)" && false)
	@echo "  Checking line length..."
	@! awk 'length > 80' $(CORE_DIR)/*.cob $(ADAPTERS_DIR)/*.cob $(AGENTS_DIR)/*.cob $(TOOLS_DIR)/*.cob 2>/dev/null | grep . || (echo "$(RED)✗ Found lines longer than 80 characters$(NC)" && false)
	@echo "$(GREEN)✓ Lint checks passed$(NC)"

# Install to system (for the brave)
.PHONY: install
install: build
	@echo "$(YELLOW)Installing LangChain COBOL Edition...$(NC)"
	@echo "$(RED)Warning: This will install COBOL AI components system-wide.$(NC)"
	@echo "$(RED)Your mainframe administrator has been notified (just kidding).$(NC)"
	@read -p "Continue? [y/N] " -n 1 -r; \
	echo ""; \
	if [[ $$REPLY =~ ^[Yy]$$ ]]; then \
		sudo cp $(LIB_DIR)/*.so /usr/local/lib/; \
		sudo cp $(BUILD_DIR)/* /usr/local/bin/; \
		sudo ldconfig; \
		echo "$(GREEN)✓ Installation complete. May Grace Hopper have mercy on your soul.$(NC)"; \
	else \
		echo "$(YELLOW)Installation cancelled. Probably a wise choice.$(NC)"; \
	fi

# Quick test to see if environment is set up
.PHONY: check-env
check-env:
	@echo "$(BLUE)Checking environment...$(NC)"
	@which cobc > /dev/null 2>&1 || (echo "$(RED)✗ GnuCOBOL not found. Please install: sudo apt-get install gnucobol$(NC)" && false)
	@which gcc > /dev/null 2>&1 || (echo "$(RED)✗ GCC not found. Please install: sudo apt-get install gcc$(NC)" && false)
	@pkg-config --exists libcurl || (echo "$(RED)✗ libcurl not found. Please install: sudo apt-get install libcurl4-openssl-dev$(NC)" && false)
	@pkg-config --exists json-c || (echo "$(RED)✗ json-c not found. Please install: sudo apt-get install libjson-c-dev$(NC)" && false)
	@echo "$(GREEN)✓ Environment check passed$(NC)"
	@if [ -z "$$LLM_API_KEY" ]; then \
		echo "$(YELLOW)⚠ LLM_API_KEY not set. You'll need this to run examples.$(NC)"; \
	else \
		echo "$(GREEN)✓ LLM_API_KEY is set$(NC)"; \
	fi

# Fun target for the curious
.PHONY: why
why:
	@echo "$(YELLOW)Why not?$(NC)"
	@echo ""
	@echo "COBOL processes $$3 trillion in commerce annually."
	@echo "43% of banking systems run on COBOL."
	@echo "There are 220 billion lines of COBOL in production."
	@echo ""
	@echo "If COBOL is good enough for your paycheck,"
	@echo "it's good enough for your AI."
	@echo ""
	@echo "$(GREEN)This is the way.$(NC)"

.DEFAULT_GOAL := help