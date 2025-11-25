/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  error.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */

#define     ERROR_BASE              0x600 
#define     UNKNOWN_CMMD            ERROR_BASE + 2
#define     ILLEGAL_CMMD            ERROR_BASE + 3
#define     EXCEEDED_MAX_LENGTH     ERROR_BASE + 4
#define     ENDIF_BEFORE_IF         ERROR_BASE + 6
#define     NOTHING_TO_IF           ERROR_BASE + 7
#define     NOTHING_TO_ZERO         ERROR_BASE + 8
#define     SYM_NOT_FOUND           ERROR_BASE + 10
#define     SYMBOL_ALREADY_DEFINED  ERROR_BASE + 11
#define     LABEL_NAME_NOT_UNIQUE   ERROR_BASE + 12
#define     NO_VALUE_TO_DEFINE      ERROR_BASE + 13
#define     USER_DEFINED_SYN        ERROR_BASE + 16
#define     MAX_REPT_NESTED         ERROR_BASE + 17
#define     ILLEGAL_REPT_COUNT      ERROR_BASE + 18
#define     REND_BEFORE_REPT        ERROR_BASE + 19
#define     LINE_ERROR              ERROR_BASE + 20
#define     ENDIF_NOT_FOUND         ERROR_BASE + 21
#define     MAX_TOKENS              ERROR_BASE + 22

                                               
#define     GENERAL                 0 
#define     BEGIN_TOO_EARLY         GENERAL + 1
#define     OPEN_SOURCE_FILE        GENERAL + 2
#define     SYM_TABLE_FULL          GENERAL + 3
#define     UNABLE_TO_PUSH_BACK     GENERAL + 4
#define     RESOLVING_MAJ_RULES     GENERAL + 5
#define     RESOLVING_MIN_RULES     GENERAL + 6
#define     INCOMPLETE_SPEC_FILE    GENERAL + 7
#define     OPENING_SPEC_FILE       GENERAL + 8 
#define     OPENING_STORE_FILE      GENERAL + 9
#define     OPENING_LOAD_FILE       GENERAL + 10
#define     TOO_MANY_CLASSES        GENERAL + 11
#define     TOO_MANY_RULES          GENERAL + 12
#define     TOO_MANY_IN_RULE_LIST   GENERAL + 13
#define     MAC_FILE_ERR            GENERAL + 14
#define     INCLUDE_FILE_ERR        GENERAL + 15
#define     EXCEEDED_GEN_LIST       GENERAL + 16
#define     OPEN_EXP_FILE           GENERAL + 17
#define     OPEN_LISTING_FILE       GENERAL + 18
#define     OPEN_XREF_FILE          GENERAL + 19
#define     LABEL_TABLE_FULL        GENERAL + 20
#define     REF_TABLE_FULL          GENERAL + 21
#define     OPENING_OUTPUT_FILE     GENERAL + 22
#define     LC_OVERFLOW             GENERAL + 23
#define     MEM_ALLOCATION          GENERAL + 24   
#define     OBJ_AND_CMMD_LINE_FILE  GENERAL + 25
