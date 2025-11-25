#ifndef TM_FLT_H
#define TM_FLT_H
/*
 *                             tm_flt.h
 *
 *         header defining the flags used by TMs when reporting
 *         FAULTS to the TC
 *  
 *  Revision History:
 *      01/25/90    DST     Typecast constants to LWORDs
 */
                            
#define FLT_RELOAD_DRVR     (LWORD) 0x00000000
#define FLT_NO_RELOAD       (LWORD) 0x00000001
#define FLT_ERR_MSG         (LWORD) 0x00000002
#define FLT_ERR_DATA        (LWORD) 0x00000004
#define FLT_TC_CLEARED      (LWORD) 0x80000000

#endif /* TM_FLT_H */
