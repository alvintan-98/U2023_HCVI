/***********************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 ***********************************************************************/
 
/*
 *  am7990_globals.h - function prototype for file ../tc_rom/tc_am7990_globals.c
 *                                        and file ../tc_rom/am7990_globals.s
 */
/*  Revision History:
 *  
 *  04-06-92    FLB     Changed from using 'volatile' to 'VOLATILE' to eliminate
 *                          warnings gotten from C++ in Aegis.
 *  12-17-91    FLB     Added multiple inclusion protection.
 *                      Added inclusion of am7990.h because array size definitions are
 *                          there.
 *  07-24-91    FLB     Added descriptor 'volatile' to all so that MicroTec optimizer
 *                          would do the correct thing.
 *  06-25-91    FLB     Created file so that the prototypes can be automatically
 *                          inherited and checked.  
 *                      Added size information to array prototypes so that 'sizeof'
 *                          can be used upon them.
 */
/*
 *  prototype only in ANSI C
 */
#ifndef AM7990_GLOBALS_H
#define AM7990_GLOBALS_H

#include <util/ltx_trans_path.h>
#include "include/am7990.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */

extern mdesc              gRcRing[RRNG_SIZE];
extern mdesc              gTmRing[TRNG_SIZE];
extern init_blk           gInitBlk;
extern msg_head           gRcHeads[RRNG_SIZE >> 1];
extern msg_head           gTmHeads[TRNG_SIZE >> 1];
extern msg_head           gAckPacket;
extern msg_head           gSndAckPacket;
extern BYTE               gHoldData[MAX_DATA_LEN + CRC_SIZE];
extern BYTE     VOLATILE  gCurCsr0;
extern WORD               gaCsr0[256];
extern INT      VOLATILE  gBufCount;
extern INT      VOLATILE  gCurRr;
extern INT      VOLATILE  gCurTr;
extern INT      VOLATILE  gCurRh;
extern INT      VOLATILE  gCurTh;
extern INT      VOLATILE  gCurRcvd;
extern INT      VOLATILE  gBufLen;
extern INT      VOLATILE  gInOrder;
extern INT      VOLATILE  gSynched;
extern INT      VOLATILE  gAcked;
extern INT      VOLATILE  gSndSynched;
extern INT      VOLATILE  gSizeTot;
extern BYTE     VOLATILE  gLastID;
extern WORD     VOLATILE  gLastType;
extern WORD     VOLATILE  gOffset;
extern BYTE     VOLATILE  gLastAcked;
extern BYTE              *gRcvBuffer;
extern WORD     VOLATILE  gCommand;
extern WORD     VOLATILE tcif_stat;
extern WORD     VOLATILE enet_flag;
extern LWORD vme_control;
extern LWORD vme_rx_buff;
extern WORD  gNicType;
extern WORD  glbif_flag;
extern LWORD tc_rom_berr_rtn;
extern LWORD tc_rom_berr_flg;
extern LWORD tc_rom_berr_pc;
	
/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* AM7990_GLOBALS_H */

