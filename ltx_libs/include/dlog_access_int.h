/*
 * dlog_access_int.h - include file, defining access routines used to access
 *          the binary dlog stream internal to LTX.  MUST be used in
 *          conjunction with dlog_access.h.
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  95-09-28    nonny     Created
 */



#ifndef DLOG_ACCESS_INT_H
#define DLOG_ACCESS_INT_H  

#ifdef  _LTX_CXX
    extern "C" {
#endif

extern  long            dl_tname_index (DLG_REC *dl_rec, DL_STAT *status);

#ifdef  _LTX_CXX
    }
#endif

#endif
