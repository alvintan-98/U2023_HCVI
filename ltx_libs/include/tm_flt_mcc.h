/*
 *                             tm_flt.h
 *
 *         header defining the flags used by TMs when reporting
 *         FAULTS to the TC
 *  
 *  Revision History:
 *      01/25/90    DST     Typecast constants to LWORDs
 */
                            
#define FLT_RELOAD_DRVR     $00000000
#define FLT_NO_RELOAD       $00000001
#define FLT_ERR_MSG         $00000002
#define FLT_ERR_DATA        $00000004
#define FLT_TC_CLEARED      $80000000
