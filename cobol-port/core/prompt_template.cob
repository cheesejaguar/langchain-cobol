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
       IDENTIFICATION DIVISION.
       PROGRAM-ID. PROMPT-TEMPLATE.
       AUTHOR. LangChain COBOL Team.
       DATE-WRITTEN. 2024-01-01.
       REMARKS. Like mail merge, but for artificial intelligence.
       
       ENVIRONMENT DIVISION.
       CONFIGURATION SECTION.
       SPECIAL-NAMES.
      *> No special names needed - COBOL is special enough
       
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      *> Constants for template processing
       01  WS-CONSTANTS.
           05  WS-MAX-VARS         PIC 9(2) VALUE 20.
           05  WS-MAX-LENGTH       PIC 9(4) VALUE 4000.
           05  WS-VAR-DELIMITER    PIC X VALUE "{".
           05  WS-VAR-END          PIC X VALUE "}".
       
      *> Working variables for template processing
       01  WS-WORK-AREAS.
           05  WS-TEMPLATE-POS     PIC 9(4) COMP.
           05  WS-RESULT-POS       PIC 9(4) COMP.
           05  WS-VAR-START        PIC 9(4) COMP.
           05  WS-VAR-END-POS      PIC 9(4) COMP.
           05  WS-VAR-LENGTH       PIC 9(4) COMP.
           05  WS-VAR-INDEX        PIC 9(2) COMP.
           05  WS-FOUND-FLAG       PIC X VALUE "N".
               88  VAR-FOUND       VALUE "Y".
               88  VAR-NOT-FOUND   VALUE "N".
           05  WS-CURRENT-CHAR     PIC X.
           05  WS-VAR-NAME         PIC X(50).
           05  WS-VAR-VALUE        PIC X(500).
       
      *> Status indicators
       01  WS-STATUS.
           05  WS-RETURN-CODE      PIC S9(4) COMP VALUE ZERO.
               88  SUCCESS         VALUE ZERO.
               88  ERROR-OCCURRED  VALUE 1 THRU 99.
           05  WS-ERROR-MESSAGE    PIC X(100).
       
       LINKAGE SECTION.
      *> Input template with {variable} placeholders
       01  LK-TEMPLATE             PIC X(4000).
       
      *> Variable table for substitution
       01  LK-VARIABLES.
           05  LK-VAR-COUNT        PIC 9(2) COMP.
           05  LK-VAR-TABLE OCCURS 20 TIMES.
               10  LK-VAR-NAME     PIC X(50).
               10  LK-VAR-VALUE    PIC X(500).
       
      *> Output result after substitution
       01  LK-RESULT               PIC X(4000).
       
      *> Return code
       01  LK-RETURN-CODE          PIC S9(4) COMP.
       
       PROCEDURE DIVISION USING LK-TEMPLATE
                                LK-VARIABLES
                                LK-RESULT
                                LK-RETURN-CODE.
       
       MAIN-PROCESSING.
      *> Main entry point - like if __name__ == "__main__" but COBOL
           PERFORM INITIALIZE-PROCESSING
           PERFORM PROCESS-TEMPLATE
           PERFORM FINALIZE-PROCESSING
           GOBACK.
       
       INITIALIZE-PROCESSING.
      *> Set up our AI stack on 1959 technology
           MOVE SPACES TO LK-RESULT
           MOVE SPACES TO WS-ERROR-MESSAGE
           MOVE ZERO TO WS-RETURN-CODE
           MOVE 1 TO WS-TEMPLATE-POS
           MOVE 1 TO WS-RESULT-POS
           .
       
       PROCESS-TEMPLATE.
      *> The heart of template processing - where variables become values
           PERFORM UNTIL WS-TEMPLATE-POS > WS-MAX-LENGTH
                   OR LK-TEMPLATE(WS-TEMPLATE-POS:1) = LOW-VALUES
               
               MOVE LK-TEMPLATE(WS-TEMPLATE-POS:1) TO WS-CURRENT-CHAR
               
               IF WS-CURRENT-CHAR = WS-VAR-DELIMITER
      *> Found a variable placeholder - it's substitution time!
                   PERFORM EXTRACT-VARIABLE-NAME
                   IF VAR-FOUND
                       PERFORM SUBSTITUTE-VARIABLE
                   ELSE
      *> Not a variable, just a lonely curly brace
                       MOVE WS-CURRENT-CHAR TO 
                           LK-RESULT(WS-RESULT-POS:1)
                       ADD 1 TO WS-RESULT-POS
                       ADD 1 TO WS-TEMPLATE-POS
                   END-IF
               ELSE
      *> Regular character - copy as-is
                   IF WS-CURRENT-CHAR = SPACE AND
                      WS-TEMPLATE-POS > 1 AND
                      LK-TEMPLATE(WS-TEMPLATE-POS - 1:1) = SPACE
      *> Skip extra spaces (COBOL already has enough spaces)
                       ADD 1 TO WS-TEMPLATE-POS
                   ELSE
                       MOVE WS-CURRENT-CHAR TO 
                           LK-RESULT(WS-RESULT-POS:1)
                       ADD 1 TO WS-RESULT-POS
                       ADD 1 TO WS-TEMPLATE-POS
                   END-IF
               END-IF
           END-PERFORM
           .
       
       EXTRACT-VARIABLE-NAME.
      *> Extract variable name from {variable} format
           MOVE "N" TO WS-FOUND-FLAG
           MOVE SPACES TO WS-VAR-NAME
           ADD 1 TO WS-TEMPLATE-POS
           MOVE WS-TEMPLATE-POS TO WS-VAR-START
           
      *> Find the closing brace
           PERFORM VARYING WS-VAR-END-POS FROM WS-VAR-START BY 1
                   UNTIL WS-VAR-END-POS > WS-MAX-LENGTH
                   OR LK-TEMPLATE(WS-VAR-END-POS:1) = WS-VAR-END
                   OR LK-TEMPLATE(WS-VAR-END-POS:1) = LOW-VALUES
               CONTINUE
           END-PERFORM
           
           IF LK-TEMPLATE(WS-VAR-END-POS:1) = WS-VAR-END
      *> Found complete variable
               COMPUTE WS-VAR-LENGTH = WS-VAR-END-POS - WS-VAR-START
               IF WS-VAR-LENGTH > 0 AND WS-VAR-LENGTH <= 50
                   MOVE LK-TEMPLATE(WS-VAR-START:WS-VAR-LENGTH) 
                       TO WS-VAR-NAME
                   MOVE "Y" TO WS-FOUND-FLAG
                   ADD 1 TO WS-VAR-END-POS
                   MOVE WS-VAR-END-POS TO WS-TEMPLATE-POS
               END-IF
           END-IF
           .
       
       SUBSTITUTE-VARIABLE.
      *> Replace variable with its value - the magic happens here
           MOVE SPACES TO WS-VAR-VALUE
           MOVE "N" TO WS-FOUND-FLAG
           
      *> Search for variable in our table
           PERFORM VARYING WS-VAR-INDEX FROM 1 BY 1
                   UNTIL WS-VAR-INDEX > LK-VAR-COUNT
                   OR WS-VAR-INDEX > WS-MAX-VARS
                   OR VAR-FOUND
               
               IF LK-VAR-NAME(WS-VAR-INDEX) = WS-VAR-NAME
                   MOVE LK-VAR-VALUE(WS-VAR-INDEX) TO WS-VAR-VALUE
                   MOVE "Y" TO WS-FOUND-FLAG
               END-IF
           END-PERFORM
           
           IF VAR-FOUND
      *> Copy the value to result
               PERFORM COPY-VALUE-TO-RESULT
           ELSE
      *> Variable not found - leave placeholder as-is
      *> (Better than crashing the mainframe)
               STRING "{" DELIMITED BY SIZE
                      WS-VAR-NAME DELIMITED BY SPACE
                      "}" DELIMITED BY SIZE
                      INTO LK-RESULT
                      WITH POINTER WS-RESULT-POS
               END-STRING
           END-IF
           .
       
       COPY-VALUE-TO-RESULT.
      *> Copy substituted value to result buffer
           MOVE 1 TO WS-VAR-LENGTH
           
      *> Find actual length of value (trim trailing spaces)
           PERFORM VARYING WS-VAR-LENGTH FROM 500 BY -1
                   UNTIL WS-VAR-LENGTH = 1
                   OR WS-VAR-VALUE(WS-VAR-LENGTH:1) NOT = SPACE
               CONTINUE
           END-PERFORM
           
      *> Copy non-space characters
           PERFORM VARYING WS-VAR-START FROM 1 BY 1
                   UNTIL WS-VAR-START > WS-VAR-LENGTH
                   OR WS-RESULT-POS > WS-MAX-LENGTH
               
               IF WS-VAR-VALUE(WS-VAR-START:1) NOT = LOW-VALUES
                   MOVE WS-VAR-VALUE(WS-VAR-START:1) 
                       TO LK-RESULT(WS-RESULT-POS:1)
                   ADD 1 TO WS-RESULT-POS
               END-IF
           END-PERFORM
           .
       
       FINALIZE-PROCESSING.
      *> Clean up and set return status
           IF WS-RETURN-CODE = ZERO
               MOVE ZERO TO LK-RETURN-CODE
      *> Success! Your COBOL just did template substitution
           ELSE
               MOVE WS-RETURN-CODE TO LK-RETURN-CODE
      *> Something went wrong - check your curly braces
           END-IF
           .
       
       END PROGRAM PROMPT-TEMPLATE.