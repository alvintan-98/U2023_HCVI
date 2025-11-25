/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  output.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */

 typedef struct
    {
    TEXT name[MAXLEN_SYMBOL_NAME + 1];
    COUNT value;
    BOOL defined;
    } GBL_SYM, *GBL_REC;          

 typedef struct
    {
    COUNT sym_ref_no;
    COUNT addr;
    } SYM_REF;          

