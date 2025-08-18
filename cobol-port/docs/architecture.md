# LangChain COBOL Architecture

> *"Bridging the gap between punch cards and prompt engineering"*

## Overview

This document describes the architecture of LangChain COBOL Edition, a full port of LangChain's core functionality to COBOL. Yes, we really did this. No, we're not sorry.

## System Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                     APPLICATION LAYER                           │
│                                                                 │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐        │
│  │   Examples   │  │   Custom     │  │   CICS       │        │
│  │   Programs   │  │   Agents     │  │   Trans      │        │
│  └──────┬───────┘  └──────┬───────┘  └──────┬───────┘        │
│         │                  │                  │                 │
├─────────┼──────────────────┼──────────────────┼─────────────────┤
│         │                  │                  │                 │
│         ▼                  ▼                  ▼                 │
│                      AGENT LAYER                                │
│  ┌───────────────────────────────────────────────────┐        │
│  │            ReAct Agent Framework                   │        │
│  │    "REASONING-AND-ACTING-DIVISION"               │        │
│  └───────────────────┬───────────────────────────────┘        │
│                      │                                         │
├──────────────────────┼───────────────────────────────────────┤
│                      ▼                                         │
│                 CORE MODULES                                   │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐    │
│  │  Prompt  │  │  Memory  │  │  Chain   │  │  Tool    │    │
│  │ Template │  │  Buffer  │  │ Executor │  │ Registry │    │
│  └────┬─────┘  └────┬─────┘  └────┬─────┘  └────┬─────┘    │
│       │              │              │              │           │
├───────┼──────────────┼──────────────┼──────────────┼──────────┤
│       │              │              │              │           │
│       ▼              ▼              ▼              ▼           │
│                  ADAPTER LAYER                                 │
│  ┌──────────────────────────────────────────────────┐        │
│  │     HTTP-LLM Adapter (OpenAI Compatible)         │        │
│  │     "Connecting 1959 to 2024"                    │        │
│  └────────────────────┬─────────────────────────────┘        │
│                       │                                        │
├───────────────────────┼─────────────────────────────────────┤
│                       ▼                                        │
│                 C BRIDGE LAYER                                 │
│  ┌──────────────┐              ┌──────────────┐             │
│  │  HTTP Bridge │              │  JSON Bridge │             │
│  │  (libcurl)   │              │  (json-c)    │             │
│  └──────┬───────┘              └──────┬───────┘             │
│         │                              │                      │
├─────────┼──────────────────────────────┼──────────────────────┤
│         │                              │                      │
│         ▼                              ▼                      │
│              EXTERNAL SERVICES                                │
│  ┌──────────────────────────────────────────────────┐       │
│  │            OpenAI API / LLM Providers             │       │
│  │         "The Cloud (invented after COBOL)"        │       │
│  └──────────────────────────────────────────────────┘       │
└─────────────────────────────────────────────────────────────┘
```

## Module Descriptions

### Core Modules

#### PROMPT-TEMPLATE (`core/prompt_template.cob`)
- **Purpose**: Variable substitution in prompt templates
- **Analogy**: Like Python f-strings, but with MOVE statements
- **Key Features**:
  - Handles templates up to 4000 characters
  - Supports up to 20 variables
  - Space-efficient COBOL string handling
- **Interface**:
  ```cobol
  CALL "PROMPT-TEMPLATE" USING template, variables, result, return-code
  ```

#### MEMORY-BUFFER (`core/memory_buffer.cob`)
- **Purpose**: Conversation history management
- **Storage**: Indexed file system (VSAM-style)
- **Capacity**: 100 messages per conversation
- **Operations**:
  - APPEND: Add message to buffer
  - RETRIEVE: Get conversation history
  - CLEAR: Reset conversation
  - COUNT: Get message count

#### CHAIN-EXECUTOR (`core/chain_executor.cob`)
- **Purpose**: Orchestrate prompt → LLM → response flow
- **Components**:
  - Template processing
  - LLM invocation
  - Response parsing
  - Error handling

#### TOOL-REGISTRY (`core/tool_registry.cob`)
- **Purpose**: Dynamic tool registration and invocation
- **Analogy**: "A yellow pages phone book for AI tools"
- **Features**:
  - Register tool name → program mapping
  - Dynamic CALL based on tool selection
  - Input/output marshalling

### Adapter Layer

#### HTTP-LLM (`adapters/http_llm.cob`)
- **Purpose**: Interface with LLM providers via HTTP
- **Supported Providers**:
  - OpenAI
  - Any OpenAI-compatible endpoint
- **Configuration**:
  - `LLM_API_KEY`: Authentication token
  - `LLM_MODEL`: Model selection (e.g., "gpt-4")
  - `LLM_API_BASE`: Custom endpoint URL

### C Bridge Layer

#### HTTP Bridge (`c/http_bridge.c`)
- **Library**: libcurl
- **Functions**:
  - `http_get()`: GET requests
  - `http_post()`: POST requests with JSON payloads
  - `http_set_auth()`: Bearer token authentication
- **Buffer Sizes**:
  - Max URL: 256 chars
  - Max Body: 8192 chars
  - Max Response: 16384 chars

#### JSON Bridge (`c/json_bridge.c`)
- **Library**: json-c
- **Functions**:
  - `json_parse()`: Parse JSON strings
  - `json_get_string()`: Extract string values
  - `json_create_object()`: Build JSON objects
  - `json_to_string()`: Serialize to JSON
- **Path Notation**: Supports dot notation and array indices
  - Example: `"choices[0].message.content"`

## Data Flow

### 1. Prompt Generation
```
User Input → PROMPT-TEMPLATE → Formatted Prompt
    │              │                    │
    └─ Variables ──┘                    ▼
                                  CHAIN-EXECUTOR
```

### 2. LLM Invocation
```
CHAIN-EXECUTOR → HTTP-LLM → JSON Bridge → HTTP Bridge
       │            │           │             │
       └─ Prompt ───┘           └─ Build ────┘
                                   Request
                                      │
                                      ▼
                                 OpenAI API
```

### 3. Response Processing
```
OpenAI API → HTTP Bridge → JSON Bridge → HTTP-LLM
     │            │            │            │
     └─ JSON ─────┘            └─ Parse ────┘
                                    │
                                    ▼
                              CHAIN-EXECUTOR
                                    │
                                    ▼
                              User Output
```

## Memory Management

### Fixed Buffer Sizes
All buffers are fixed-size to accommodate COBOL's static memory model:

| Component | Buffer Size | Rationale |
|-----------|------------|-----------|
| Prompt Template | 4000 chars | "One page of greenbar paper" |
| Message Content | 2000 chars | Reasonable conversation turn |
| API Response | 16384 chars | GPT-4 max response |
| Conversation Buffer | 20000 chars | ~10 messages |

### File-Based Persistence
- **Location**: `$LANGCHAIN_COBOL_STATE_DIR` or `/tmp/langchain_cobol`
- **Format**: Indexed sequential (ISAM-style)
- **Naming**: `memory_[conversation-id].dat`

## Error Handling

### Status Codes
Following COBOL convention, all modules return status codes:

| Code | Meaning | Action |
|------|---------|--------|
| 0 | Success | Continue processing |
| 1 | Invalid input | Check parameters |
| 2 | File error | Check permissions |
| 3 | Network error | Retry with backoff |
| 4 | Auth error | Check API key |
| 99 | Unknown error | Check logs |

### Error Messages
Each module maintains an error message buffer for debugging:
```cobol
DISPLAY "ERROR: " WS-ERROR-MESSAGE
```

## Performance Considerations

### Mainframe Optimization
- **Binary Search**: Use `SEARCH ALL` for sorted tables
- **Minimal I/O**: Batch file operations where possible
- **String Operations**: Avoid excessive STRING/UNSTRING
- **Memory**: Pre-allocate buffers, no dynamic allocation

### Modern Optimization
- **Connection Reuse**: Single CURL handle per session
- **JSON Caching**: Parse once, reference multiple times
- **Async Options**: Not implemented (COBOL doesn't do async)

## Extension Points

### Adding New Tools
1. Create tool program following naming convention
2. Implement standard interface:
   ```cobol
   LINKAGE SECTION.
   01  LK-INPUT     PIC X(1000).
   01  LK-OUTPUT    PIC X(1000).
   01  LK-STATUS    PIC S9(4) COMP.
   ```
3. Register with TOOL-REGISTRY

### Adding New LLM Providers
1. Extend HTTP-LLM adapter
2. Map provider-specific JSON format
3. Handle authentication method

### CICS Integration
For mainframe deployment:
1. Replace `http_bridge.c` calls with `EXEC CICS WEB`
2. Use CICS temporary storage for memory
3. Implement transaction boundaries

## Security Considerations

### API Key Management
- **Never hardcode keys** in COBOL source
- Use environment variables or RACF-protected datasets
- Implement key rotation capability

### Input Validation
- Check for buffer overflows (COBOL helps here)
- Validate JSON structure before parsing
- Sanitize user inputs for prompt injection

### Audit Trail
- Log all LLM invocations
- Track token usage per conversation
- Implement rate limiting

## Y2K Compliance

All date handling uses 4-digit years:
```cobol
01  WS-CURRENT-DATE.
    05  WS-YEAR    PIC 9(4).  *> Not 9(2)!
    05  WS-MONTH   PIC 9(2).
    05  WS-DAY     PIC 9(2).
```

Tested boundaries:
- 1999-12-31 23:59:59
- 2000-01-01 00:00:00
- 2038-01-19 03:14:07 (Unix epoch limit)

## Conclusion

This architecture successfully bridges 65 years of computing history, connecting COBOL's reliable, transaction-processing heritage with modern AI capabilities. While unconventional, the design proves that with enough determination (and C bridges), any language can participate in the AI revolution.

As we say in the COBOL world: "It compiles, it runs, it processes your payroll, and now it talks to GPT-4. What more could you want?"

---

*"Making the impossible unnecessarily possible since 2024"*