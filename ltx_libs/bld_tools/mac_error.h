/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  mac_error.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */


#define     MAC_BASE                0x400
#define     REDEFINED_MACRO         MAC_BASE + 2
#define     BAD_MAC_ARG             MAC_BASE + 3
#define     OUT_OF_RANGE_DOLLAR     MAC_BASE + 4
#define     MEND_NOT_FOUND          MAC_BASE + 6
#define     BAD_CHAR_MACRO          MAC_BASE + 7
#define     NOTHING_TO_MACRO        MAC_BASE + 8
#define     TOO_MANY_S_SUBS         MAC_BASE + 9
#define     NO_MEND                 MAC_BASE + 10
#define     MAX_MACRO               MAC_BASE + 11

