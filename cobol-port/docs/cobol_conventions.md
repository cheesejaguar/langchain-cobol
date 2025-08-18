# COBOL Coding Conventions for LangChain

> *"IDENTIFICATION DIVISION is where you identify with your inner mainframe programmer"*

## Overview

This document outlines the COBOL coding standards for the LangChain COBOL Edition. These conventions ensure our AI-powered COBOL code is as readable as a 1970s programming manual and as maintainable as your bank's core system.

## File Structure

### The Sacred Divisions

Every COBOL program in this project SHALL contain the following divisions, in this exact order, because COBOL demands it:

```cobol
      *================================================================*
      * Program: YOUR-PROGRAM-NAME
      * Purpose: Brief description that mentions AI at least once
      * Author:  Your Name (and Grace Hopper's spirit)
      * Date:    Current date in YYYY-MM-DD (Y2K compliant, always)
      *================================================================*
       IDENTIFICATION DIVISION.
       PROGRAM-ID. YOUR-PROGRAM-NAME.
       AUTHOR. Your Name.
       DATE-WRITTEN. 2024-01-01.
       REMARKS. This is where you explain why COBOL needs AI.
       
       ENVIRONMENT DIVISION.
       *> Where we configure our mainframe for the 21st century
       
       DATA DIVISION.
       *> Where we store our prompts and responses
       
       PROCEDURE DIVISION.
       *> Where the magic happens (slowly but reliably)
```

## Naming Conventions

### Program Names
- Maximum 30 characters (COBOL limit, not ours)
- Use hyphens, not underscores: `PROMPT-TEMPLATE` not `PROMPT_TEMPLATE`
- Prefix with module type:
  - `LLM-` for LLM adapters
  - `TOOL-` for tools
  - `AGENT-` for agents
  - `UTIL-` for utilities
  - `TEST-` for test programs

### Variable Names
```cobol
       01  WS-OPENAI-API-KEY        PIC X(100).
           *> WS = Working Storage (where we work)
       01  LS-TEMP-RESPONSE          PIC X(4000).
           *> LS = Local Storage (stays local)
       01  LK-PROMPT-TEXT            PIC X(1000).
           *> LK = Linkage (for passing between programs)
```

### Paragraph Names
```cobol
       MAIN-PROCESSING.
           *> Main entry point - like if __name__ == "__main__"
           
       INITIALIZE-AI-COMPONENTS.
           *> Set up our AI stack on 1959 technology
           
       CALL-OPENAI-API.
           *> The most anachronistic paragraph name ever
           
       CLEANUP-AND-EXIT.
           *> Because even AI needs proper cleanup
```

## Code Layout

### Column Rules (Because It's Still 1959 in Here)
- Columns 1-6: Sequence numbers (or spaces, we're not keeping punch cards)
- Column 7: Special characters (* for comments, - for continuation)
- Columns 8-11: Area A (DIVISION, SECTION, paragraph names, 01 levels)
- Columns 12-72: Area B (everything else)
- Columns 73-80: Identification (or your favorite 8-character joke)

```cobol
      *23456789012345678901234567890123456789012345678901234567890123456789012
       01  WS-AI-PROMPT.
           05  WS-PROMPT-TEMPLATE    PIC X(500).
           05  WS-PROMPT-VARIABLES.
               10  WS-VAR-NAME       PIC X(50) OCCURS 10 TIMES.
               10  WS-VAR-VALUE      PIC X(200) OCCURS 10 TIMES.
```

## Documentation Standards

### Program Headers
Every program MUST have a header that explains its existence:

```cobol
      *================================================================*
      * Program: PROMPT-TEMPLATE
      * 
      * Purpose: 
      *   Implements prompt template substitution for LangChain COBOL.
      *   Like Python f-strings, but with more MOVE statements.
      *
      * Usage:
      *   CALL "PROMPT-TEMPLATE" USING template, variables, result
      *
      * Notes:
      *   - Y2K compliant since inception
      *   - Handles prompts up to 4000 characters (one page of greenbar)
      *   - No punch cards were harmed in the making of this program
      *
      * Maintenance Log:
      *   2024-01-01 - Initial version (New Year, New COBOL AI)
      *================================================================*
```

### Inline Comments
Be generous with comments. Future maintainers need to understand why we did this:

```cobol
       MOVE "gpt-4" TO WS-MODEL-NAME.
      *> Yes, we're really calling GPT-4 from COBOL
      *> No, this is not a drill
      *> Your mainframe is now AI-powered
       
       PERFORM VARYING WS-INDEX FROM 1 BY 1
               UNTIL WS-INDEX > WS-MAX-RETRIES
      *> Retry logic because even OpenAI has mainframe-like reliability needs
           CALL "HTTP-POST" USING WS-API-URL WS-REQUEST-BODY
           IF RETURN-CODE = ZERO
               EXIT PERFORM
           END-IF
      *> If at first you don't succeed, blame network latency
       END-PERFORM.
```

## Error Handling

### The COBOL Way
```cobol
       CALL "LLM-COMPLETE" USING WS-PROMPT
           ON EXCEPTION
               DISPLAY "ERROR: Even COBOL can't fix this AI hallucination"
               MOVE "DEFAULT-RESPONSE" TO WS-RESULT
           NOT ON EXCEPTION
               DISPLAY "SUCCESS: Your mainframe just talked to GPT-4"
       END-CALL.
```

### Status Codes
```cobol
       88  API-SUCCESS           VALUE "00".
       88  API-AUTH-FAILED       VALUE "01".
       88  API-RATE-LIMITED      VALUE "02".
       88  API-MODEL-OVERLOADED  VALUE "03".
       88  API-TIMEOUT           VALUE "04".
       88  API-UNKNOWN-ERROR     VALUE "99".
      *> Because even AI needs COBOL-style status codes
```

## Testing Conventions

### Test Program Names
- Prefix with `TEST-`
- Include what's being tested: `TEST-PROMPT-SUBSTITUTION`
- Return 0 for success, non-zero for failure (Unix-style, not IBM-style)

### Test Structure
```cobol
       PROCEDURE DIVISION.
       MAIN-TEST.
           PERFORM TEST-SETUP
           PERFORM RUN-ALL-TESTS
           PERFORM TEST-TEARDOWN
           
           IF WS-TESTS-FAILED = ZERO
               DISPLAY "ALL TESTS PASSED - COBOL AI IS OPERATIONAL"
               MOVE ZERO TO RETURN-CODE
           ELSE
               DISPLAY "TESTS FAILED - CHECK YOUR PUNCH CARDS"
               MOVE 1 TO RETURN-CODE
           END-IF
           
           STOP RUN.
```

## Performance Considerations

### Because Every Microsecond Counted in 1970
```cobol
      *> Use SEARCH ALL for sorted tables (binary search)
       SEARCH ALL WS-TOOL-TABLE
           WHEN WS-TOOL-NAME(WS-INDEX) = WS-SEARCH-TOOL
               PERFORM CALL-TOOL
       END-SEARCH.
       
      *> Minimize PERFORM overhead for tight loops
       PERFORM PROCESS-TOKENS 
           VARYING WS-INDEX FROM 1 BY 1
           UNTIL WS-INDEX > WS-TOKEN-COUNT.
      *> Each PERFORM costs you precious mainframe cycles
```

## Special Considerations

### Y2K Compliance
All dates MUST use 4-digit years:
```cobol
       01  WS-CURRENT-DATE.
           05  WS-YEAR          PIC 9(4).  *> Not 9(2)! We learned our lesson
           05  WS-MONTH         PIC 9(2).
           05  WS-DAY           PIC 9(2).
```

### CICS Considerations
When writing CICS-compatible code:
```cobol
      *> Use EXEC CICS commands for transaction processing
       EXEC CICS WEB READ
           FORMFIELD(WS-FIELD-NAME)
           VALUE(WS-PROMPT-TEXT)
           LENGTH(WS-PROMPT-LENGTH)
       END-EXEC.
      *> Your AI prompt just came from a 3270 terminal
```

### Memory Management
Remember, we're potentially running on hardware with kilobytes of RAM:
```cobol
       01  WS-PROMPT-BUFFER     PIC X(4000).
      *> 4K should be enough for anyone's prompt
       
       01  WS-RESPONSE-BUFFER   PIC X(8000).
      *> 8K for responses - generous by 1970s standards
```

## Philosophical Guidelines

1. **Embrace the Anachronism**: Every line of code should celebrate the beautiful absurdity of calling GPT-4 from COBOL
2. **Respect the Elders**: This code might run on hardware older than the Internet
3. **Document Everything**: Someone in 2054 might need to maintain this
4. **Test Thoroughly**: Your code might process someone's mortgage application
5. **Have Fun**: You're writing AI code in COBOL - enjoy the journey

## Final Words

Remember: You're not just writing COBOL. You're writing COBOL that talks to AI. You're bridging a 65-year technology gap. You're making Grace Hopper proud while probably making her very confused.

Every `MOVE` statement is moving us toward the future. Every `PERFORM` paragraph is performing miracles. Every `CALL` is calling upon decades of computing history to do something it was never designed to do.

Code with pride. Code with purpose. Code with COBOL.

---

*"In COBOL We Trust, In AI We Hope"*