/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  header_error.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */

#define     HEADER_BASE             0x100
#define     MEND_BEFORE_MACRO       HEADER_BASE + 1
#define     IMPORT_EXPORT_ERR       HEADER_BASE + 3
#define     NOTHING_TO_INCLUDE      HEADER_BASE + 4
#define     NOTHING_TO_NAME         HEADER_BASE + 5
#define     NOTHING_TO_ORG          HEADER_BASE + 6
#define     INCLUDE_SECTION         HEADER_BASE + 7
#define     NOT_ALREADY_DEFINED     HEADER_BASE + 8
