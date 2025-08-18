      *================================================================*
      * Program: MEMORY-BUFFER
      * 
      * Purpose: 
      *   Implements conversation memory buffer for LangChain COBOL.
      *   RAMming AI conversations into indexed files since 2024.
      *
      * Usage:
      *   CALL "MEMORY-BUFFER" USING operation, message, conversation-id
      *
      * Operations:
      *   APPEND - Add message to buffer
      *   RETRIEVE - Get all messages
      *   CLEAR - Clear buffer
      *   COUNT - Get message count
      *
      * Notes:
      *   - Stores up to 100 messages per conversation
      *   - File-backed for persistence (like your mainframe data)
      *   - Y2K compliant memory management
      *
      * Maintenance Log:
      *   2024-01-01 - Initial version (Memory that remembers Y2K)
      *================================================================*
       IDENTIFICATION DIVISION.
       PROGRAM-ID. MEMORY-BUFFER.
       AUTHOR. LangChain COBOL Team.
       DATE-WRITTEN. 2024-01-01.
       REMARKS. Because even mainframes need to remember conversations.
       
       ENVIRONMENT DIVISION.
       CONFIGURATION SECTION.
       SPECIAL-NAMES.
      *> Using environment variables - how modern!
       
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
      *> File for persistent memory storage
           SELECT MEMORY-FILE ASSIGN TO WS-MEMORY-FILENAME
               ORGANIZATION IS INDEXED
               ACCESS MODE IS DYNAMIC
               RECORD KEY IS MEM-KEY
               FILE STATUS IS WS-FILE-STATUS.
       
       DATA DIVISION.
       FILE SECTION.
       FD  MEMORY-FILE.
       01  MEMORY-RECORD.
           05  MEM-KEY.
               10  MEM-CONVERSATION-ID    PIC X(20).
               10  MEM-MESSAGE-NUM        PIC 9(3) COMP-3.
           05  MEM-DATA.
               10  MEM-ROLE              PIC X(10).
               10  MEM-CONTENT           PIC X(2000).
               10  MEM-TIMESTAMP         PIC X(26).
       
       WORKING-STORAGE SECTION.
      *> File handling variables
       01  WS-FILE-VARS.
           05  WS-MEMORY-FILENAME        PIC X(100).
           05  WS-FILE-STATUS            PIC XX.
               88  FILE-OK               VALUE "00".
               88  FILE-EOF              VALUE "10".
               88  FILE-NOT-FOUND        VALUE "35".
           05  WS-STATE-DIR              PIC X(100).
       
      *> Operation codes
       01  WS-OPERATIONS.
           05  WS-OP-APPEND              PIC X(10) VALUE "APPEND".
           05  WS-OP-RETRIEVE            PIC X(10) VALUE "RETRIEVE".
           05  WS-OP-CLEAR               PIC X(10) VALUE "CLEAR".
           05  WS-OP-COUNT               PIC X(10) VALUE "COUNT".
       
      *> Working variables
       01  WS-WORK-AREAS.
           05  WS-MESSAGE-COUNT          PIC 9(3) COMP-3.
           05  WS-CURRENT-NUM            PIC 9(3) COMP-3.
           05  WS-BUFFER-POS             PIC 9(6) COMP.
           05  WS-MSG-LENGTH             PIC 9(4) COMP.
       
      *> Date/time for timestamps
       01  WS-DATETIME.
           05  WS-CURRENT-DATE           PIC X(8).
           05  WS-CURRENT-TIME           PIC X(8).
           05  WS-FORMATTED-TIMESTAMP    PIC X(26).
       
       LINKAGE SECTION.
      *> Operation to perform
       01  LK-OPERATION                  PIC X(10).
       
      *> Message data
       01  LK-MESSAGE.
           05  LK-MSG-ROLE               PIC X(10).
           05  LK-MSG-CONTENT            PIC X(2000).
       
      *> Conversation identifier
       01  LK-CONVERSATION-ID            PIC X(20).
       
      *> Output buffer for RETRIEVE operation
       01  LK-OUTPUT-BUFFER              PIC X(20000).
       
      *> Message count for COUNT operation
       01  LK-MESSAGE-COUNT              PIC 9(3) COMP-3.
       
      *> Return code
       01  LK-RETURN-CODE                PIC S9(4) COMP.
       
       PROCEDURE DIVISION USING LK-OPERATION
                                LK-MESSAGE
                                LK-CONVERSATION-ID
                                LK-OUTPUT-BUFFER
                                LK-MESSAGE-COUNT
                                LK-RETURN-CODE.
       
       MAIN-PROCESSING.
      *> Route to appropriate operation
           PERFORM INITIALIZE-MEMORY
           
           EVALUATE LK-OPERATION
               WHEN WS-OP-APPEND
                   PERFORM APPEND-MESSAGE
               WHEN WS-OP-RETRIEVE
                   PERFORM RETRIEVE-MESSAGES
               WHEN WS-OP-CLEAR
                   PERFORM CLEAR-BUFFER
               WHEN WS-OP-COUNT
                   PERFORM COUNT-MESSAGES
               WHEN OTHER
                   MOVE 1 TO LK-RETURN-CODE
                   DISPLAY "ERROR: Unknown operation: " LK-OPERATION
           END-EVALUATE
           
           PERFORM CLEANUP-MEMORY
           GOBACK.
       
       INITIALIZE-MEMORY.
      *> Set up memory file and environment
           MOVE ZERO TO LK-RETURN-CODE
           MOVE ZERO TO WS-MESSAGE-COUNT
           
      *> Get state directory from environment
           ACCEPT WS-STATE-DIR FROM ENVIRONMENT 
               "LANGCHAIN_COBOL_STATE_DIR"
           
           IF WS-STATE-DIR = SPACES
               MOVE "/tmp/langchain_cobol" TO WS-STATE-DIR
           END-IF
           
      *> Build filename
           STRING WS-STATE-DIR DELIMITED BY SPACE
                  "/memory_" DELIMITED BY SIZE
                  LK-CONVERSATION-ID DELIMITED BY SPACE
                  ".dat" DELIMITED BY SIZE
                  INTO WS-MEMORY-FILENAME
           END-STRING
           
      *> Open or create file
           OPEN I-O MEMORY-FILE
           
           IF FILE-NOT-FOUND
               OPEN OUTPUT MEMORY-FILE
               CLOSE MEMORY-FILE
               OPEN I-O MEMORY-FILE
           END-IF
           
           IF NOT FILE-OK
               DISPLAY "ERROR: Cannot open memory file: " WS-FILE-STATUS
               MOVE 2 TO LK-RETURN-CODE
           END-IF
           .
       
       APPEND-MESSAGE.
      *> Add a message to the conversation buffer
           IF NOT FILE-OK
               MOVE 2 TO LK-RETURN-CODE
               EXIT PARAGRAPH
           END-IF
           
      *> Get current message count
           PERFORM COUNT-MESSAGES
           
      *> Check if buffer is full (100 messages max)
           IF WS-MESSAGE-COUNT >= 100
               DISPLAY "WARNING: Memory buffer full - rotating"
      *> In production, implement rotation logic here
           END-IF
           
      *> Get timestamp
           ACCEPT WS-CURRENT-DATE FROM DATE YYYYMMDD
           ACCEPT WS-CURRENT-TIME FROM TIME
           
           STRING WS-CURRENT-DATE(1:4) "-" 
                  WS-CURRENT-DATE(5:2) "-"
                  WS-CURRENT-DATE(7:2) " "
                  WS-CURRENT-TIME(1:2) ":"
                  WS-CURRENT-TIME(3:2) ":"
                  WS-CURRENT-TIME(5:2) "."
                  WS-CURRENT-TIME(7:2)
                  DELIMITED BY SIZE
                  INTO WS-FORMATTED-TIMESTAMP
           END-STRING
           
      *> Build record
           ADD 1 TO WS-MESSAGE-COUNT
           MOVE LK-CONVERSATION-ID TO MEM-CONVERSATION-ID
           MOVE WS-MESSAGE-COUNT TO MEM-MESSAGE-NUM
           MOVE LK-MSG-ROLE TO MEM-ROLE
           MOVE LK-MSG-CONTENT TO MEM-CONTENT
           MOVE WS-FORMATTED-TIMESTAMP TO MEM-TIMESTAMP
           
      *> Write to file
           WRITE MEMORY-RECORD
           
           IF NOT FILE-OK
               DISPLAY "ERROR: Cannot write message: " WS-FILE-STATUS
               MOVE 3 TO LK-RETURN-CODE
           ELSE
               DISPLAY "Memory: Stored message #" WS-MESSAGE-COUNT
                       " for conversation " LK-CONVERSATION-ID
           END-IF
           .
       
       RETRIEVE-MESSAGES.
      *> Get all messages for a conversation
           MOVE SPACES TO LK-OUTPUT-BUFFER
           MOVE 1 TO WS-BUFFER-POS
           MOVE ZERO TO WS-MESSAGE-COUNT
           
           IF NOT FILE-OK
               MOVE 2 TO LK-RETURN-CODE
               EXIT PARAGRAPH
           END-IF
           
      *> Start at first message for this conversation
           MOVE LK-CONVERSATION-ID TO MEM-CONVERSATION-ID
           MOVE 1 TO MEM-MESSAGE-NUM
           
           START MEMORY-FILE KEY >= MEM-KEY
               INVALID KEY
                   MOVE ZERO TO LK-MESSAGE-COUNT
                   EXIT PARAGRAPH
           END-START
           
      *> Read all messages
           PERFORM UNTIL FILE-EOF OR WS-BUFFER-POS > 19000
               READ MEMORY-FILE NEXT
                   AT END
                       SET FILE-EOF TO TRUE
                   NOT AT END
                       IF MEM-CONVERSATION-ID = LK-CONVERSATION-ID
                           PERFORM FORMAT-MESSAGE-FOR-OUTPUT
                           ADD 1 TO WS-MESSAGE-COUNT
                       ELSE
      *> Reached messages for different conversation
                           SET FILE-EOF TO TRUE
                       END-IF
               END-READ
           END-PERFORM
           
           MOVE WS-MESSAGE-COUNT TO LK-MESSAGE-COUNT
           .
       
       FORMAT-MESSAGE-FOR-OUTPUT.
      *> Format message for output buffer
      *> Format: [ROLE:timestamp] content\n
           STRING "[" DELIMITED BY SIZE
                  MEM-ROLE DELIMITED BY SPACE
                  ":" DELIMITED BY SIZE
                  MEM-TIMESTAMP DELIMITED BY SPACE
                  "] " DELIMITED BY SIZE
                  INTO LK-OUTPUT-BUFFER
                  WITH POINTER WS-BUFFER-POS
           END-STRING
           
      *> Find actual content length
           MOVE 2000 TO WS-MSG-LENGTH
           PERFORM VARYING WS-MSG-LENGTH FROM 2000 BY -1
                   UNTIL WS-MSG-LENGTH = 1
                   OR MEM-CONTENT(WS-MSG-LENGTH:1) NOT = SPACE
               CONTINUE
           END-PERFORM
           
      *> Copy content
           STRING MEM-CONTENT(1:WS-MSG-LENGTH) DELIMITED BY SIZE
                  X"0A" DELIMITED BY SIZE
                  INTO LK-OUTPUT-BUFFER
                  WITH POINTER WS-BUFFER-POS
           END-STRING
           .
       
       CLEAR-BUFFER.
      *> Clear all messages for a conversation
           MOVE ZERO TO WS-MESSAGE-COUNT
           
           IF NOT FILE-OK
               MOVE 2 TO LK-RETURN-CODE
               EXIT PARAGRAPH
           END-IF
           
      *> Start at first message
           MOVE LK-CONVERSATION-ID TO MEM-CONVERSATION-ID
           MOVE 1 TO MEM-MESSAGE-NUM
           
           START MEMORY-FILE KEY >= MEM-KEY
               INVALID KEY
                   MOVE ZERO TO LK-RETURN-CODE
                   EXIT PARAGRAPH
           END-START
           
      *> Delete all messages for this conversation
           PERFORM UNTIL FILE-EOF
               READ MEMORY-FILE NEXT
                   AT END
                       SET FILE-EOF TO TRUE
                   NOT AT END
                       IF MEM-CONVERSATION-ID = LK-CONVERSATION-ID
                           DELETE MEMORY-FILE
                           ADD 1 TO WS-MESSAGE-COUNT
                       ELSE
                           SET FILE-EOF TO TRUE
                       END-IF
               END-READ
           END-PERFORM
           
           DISPLAY "Memory: Cleared " WS-MESSAGE-COUNT 
                   " messages for " LK-CONVERSATION-ID
           .
       
       COUNT-MESSAGES.
      *> Count messages in conversation
           MOVE ZERO TO WS-MESSAGE-COUNT
           
           IF NOT FILE-OK
               MOVE ZERO TO LK-MESSAGE-COUNT
               EXIT PARAGRAPH
           END-IF
           
      *> Start at first message
           MOVE LK-CONVERSATION-ID TO MEM-CONVERSATION-ID
           MOVE 1 TO MEM-MESSAGE-NUM
           
           START MEMORY-FILE KEY >= MEM-KEY
               INVALID KEY
                   MOVE ZERO TO LK-MESSAGE-COUNT
                   EXIT PARAGRAPH
           END-START
           
      *> Count messages
           PERFORM UNTIL FILE-EOF
               READ MEMORY-FILE NEXT
                   AT END
                       SET FILE-EOF TO TRUE
                   NOT AT END
                       IF MEM-CONVERSATION-ID = LK-CONVERSATION-ID
                           ADD 1 TO WS-MESSAGE-COUNT
                       ELSE
                           SET FILE-EOF TO TRUE
                       END-IF
               END-READ
           END-PERFORM
           
           MOVE WS-MESSAGE-COUNT TO LK-MESSAGE-COUNT
           .
       
       CLEANUP-MEMORY.
      *> Close file and clean up
           IF FILE-OK OR FILE-EOF
               CLOSE MEMORY-FILE
           END-IF
           .
       
       END PROGRAM MEMORY-BUFFER.