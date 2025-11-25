/*  tc_tm_comm.h -  include file defining TC-to-TM communications macros.
**
**      This source file is the property of LTX Corporation.
**          Copyright 1986-1995, LTX Corporation, Westwood, MA.
**                       All rights reserved.
** Revision History
**  
**  02-24-95    bkd     Added TM_STATUS_WAIT macro.
**  11-19-91    FLB     Changed macros to use new fields of base pointer.
**  10-04-91    FLB     Created file to help isolate the TC from TM COMMunications
**                          differences between tester and simulator.
*/

#ifndef TC_TM_COMM_H
#define TC_TM_COMM_H

#include "include/ltx_std.h"

extern BOOL using_sim;
/*
** These are both the same for hardware TC
*/
#define TM_STATUS(tmdptr)      tm_status(tmdptr)
#define TM_STATUS_WAIT(tmdptr) (using_sim ? tm_status_wait(tmdptr) : tm_status(tmdptr))

#include "include/tc_tm_comm_lib.ph"


#define TM_SEND_DATA(tmdptr,reg,datptr,siz)  (using_sim ?  send_tm_data (tmdptr, reg, datptr, siz) : \
                                                 tm_dma ( (WORD *)(((BYTE *) (tmdptr)->base.bptr) + (reg)), datptr, siz))

/* Note that the two SIMulator macros below ignores which register to get the data from.
 * This is how the calls which have been so far have been done.  Most are in tm_data.c.
 * If/When the ability to get the data from various registers is implemented in the
 * simulator, this macro can be changed to be correct since all callers are doing the
 * correct thing in order for the TCOS version to function correctly.
 */
#define TM_GET_DATA(tmdptr,reg,dstptr,siz)  (using_sim ? tc_dma (dstptr, tmdptr, siz) : \
                                             tc_dma (dstptr, (WORD *)(((BYTE *) (tmdptr)->base.bptr) + (reg)), siz))
    
inline void TM_GET_WORD_S (DEV_ENT *tmdptr, WORD reg, WORD dstwrd) {dstwrd = *(WORD *)(((BYTE *) (tmdptr)->base.bptr) + (reg));}
    
#define TM_GET_WORD(tmdptr,reg,dstwrd)  (using_sim ? tc_dma (&(dstwrd), tmdptr, sizeof(WORD)/sizeof(WORD)) : \
                                         TM_GET_WORD_S(tmdptr, reg, dstwrd))

inline void TM_SEND_CMD_S(DEV_ENT *tmdptr, WORD cmd) { (*((tmdptr)->base.bptr)) = cmd; }
#define TM_SEND_CMD(tmdptr,cmd)  (using_sim ? send_tm_cmd (tmdptr, cmd) : TM_SEND_CMD_S(tmdptr, cmd))
    
/* Note:
 *  Please be aware that tm_data.c contains a private version of a macro called
 *  TM_SEND_MC_CMD for multicasting a command to a TM set.  Although this is
 *  local and private, when ready to simulate such a thing, that def should
 *  be fixed and moved here.
 */

#ifdef DEBUG
#    define SHOW_AP(ap,fctstr)   if (debug_drvr & 0x02) {show_ap (ap, fctstr);}
#else
#    define SHOW_AP(ap,fctstr)  
#endif


#endif /* TC_TM_COMM_H */
