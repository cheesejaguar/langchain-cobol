# Changelog

All notable changes to LangChain COBOL Edition will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Y2K Compliance](https://en.wikipedia.org/wiki/Year_2000_problem).

## [0.1.0] - 2024-01-01

### 🎉 Initial Release: "What Hath We Wrought?"

This is the first release of LangChain COBOL Edition, bringing AI capabilities to mainframes worldwide. Grace Hopper would be proud (and probably very confused).

### Added

#### Core Features
- **Prompt Templates**: Variable substitution in prompts, COBOL-style
  - Support for up to 20 variables per template
  - Templates up to 4000 characters (one page of greenbar)
  - Space-efficient string handling

- **Memory Management**: Conversation history with file-backed persistence
  - Indexed sequential file storage (ISAM-style)
  - Support for 100 messages per conversation
  - Operations: APPEND, RETRIEVE, CLEAR, COUNT

- **C Bridges**: Because COBOL needs help with modern protocols
  - HTTP Bridge using libcurl for API calls
  - JSON Bridge using json-c for parsing/generation
  - Full support for OpenAI API format

- **LLM Integration**: Your mainframe can now talk to GPT-4
  - OpenAI-compatible endpoint support
  - Environment-based configuration
  - Bearer token authentication

- **Build System**: Makefile that would make 1970 proud
  - Targets for building, testing, and installation
  - Support for GnuCOBOL compilation
  - CI/CD via GitHub Actions

#### Examples
- `01_echo_chain`: Simple template-to-completion demonstration
- `02_qa_chain`: Multi-turn conversation with memory
- `03_tools_agent`: ReAct agent with tool usage

#### Documentation
- Comprehensive architecture documentation with ASCII diagrams
- COBOL coding conventions guide
- Mainframe deployment instructions
- Y2K compliance documentation

### Technical Specifications
- **Language**: COBOL-85 (or newer, we're not monsters)
- **Compiler**: GnuCOBOL 3.x
- **Dependencies**: libcurl, json-c
- **Platform**: Linux/Unix (mainframe-ready)
- **Buffer Sizes**: All Y2K compliant

### Known Issues
- No async support (COBOL doesn't do async)
- Maximum prompt size limited to 4000 characters
- CICS integration requires manual configuration
- No support for streaming responses (yet)

### Breaking Changes
- Everything. This is COBOL.

### Security
- API keys via environment variables only
- No hardcoded credentials
- Input validation for prompt injection protection

### Performance
- Processes AI requests at mainframe speed (slower than Python, faster than punch cards)
- Memory-efficient with fixed buffer sizes
- File I/O optimized for sequential access

### Future Plans
- CICS transaction support
- DB2 integration for memory storage
- Support for more LLM providers
- Batch job processing mode
- JCL examples for production deployment

### Contributors
- The ghost of Grace Hopper
- Every mainframe programmer who said "why not?"
- The banking systems of the world (unknowing inspiration)

### Special Thanks
- OpenAI for making an API that even COBOL can call
- The GnuCOBOL team for keeping COBOL alive
- Everyone who didn't ask "why?" but instead asked "how?"

---

*"In COBOL We Trust, In AI We Hope"*

[0.1.0]: https://github.com/langchain-ai/langchain/releases/tag/cobol-v0.1.0