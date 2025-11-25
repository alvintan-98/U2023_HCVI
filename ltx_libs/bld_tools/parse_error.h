/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  parse_error.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */


#define     PARSE_BASE              0x200
#define     SYNTAX_ERROR            PARSE_BASE + 1 
#define     UNBAL_PARENTHESES       PARSE_BASE + 2
#define     NO_EXPRESSION_PRESENT   PARSE_BASE + 3
#define     DIV_BY_ZERO             PARSE_BASE + 4
#define     INVALID_BASE            PARSE_BASE + 5
#define     NON_POSITIVE_SET        PARSE_BASE + 6
