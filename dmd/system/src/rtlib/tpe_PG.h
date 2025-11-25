/***************************************************************************************
 *
 *  Name:  	tpe_PG.h
 *
 *  Date:	5/14/01
 *
 *  Author:	Stephanie Griffin
 * 
 *  Description:	PG structures.
 *
 *  Revision History:	
 *
 *	5/14/01 S. Griffin:	Moved PG structs from tpe_usr.h
 *
 *  Copyright (c) 1996,1997 Credence Memory Systems
 *
 ***************************************************************************************/
 

//##ModelId=3FCF75A503B3
#ifndef _tpe_PG_H_
#define _tpe_PG_H_

#include "ktypes.h"

/*
 * PG uram load field segments
 */
typedef enum _uram_field {
  X_FIELD,
  Y_FIELD,
  Z_FIELD
} LOAD_FIELD;
 

/*
 * PG BlockByPassRam IDs
 */
//##ModelId=3FCF75A10386
typedef enum _BRAM_ID_ {
  BRAM0 = 0x1,
  BRAM1 = 0x2,
  BRAM  = 0x3
} BRAM_ID;

/*
 * PG execution interface
 */
RESULT TPEMeasPG(void);
int TPERunPG(void);
int TPERunPGPc(int pc);
int TPERunPGName(const char *patname);
RESULT TPEGetPGResult(void);
int TPELoadPattern(const char *name);
RESULT TPEGetAllPinsResult(void);


/*
 * PG hardware interface
 */
int TPEPGGetCgCtr(TPE_PG pg, TPE_CG cg, UINT *z, UINT *y, UINT *x);
int TPEGetLoopCounter(TPE_PG pg, TPE_LC lc, UINT *loop_cnt);

int TPEPGUramModifyLoadVal(TPE_PG pg, UINT pc, UINT loadval_z, UINT loadval_y, UINT loadval_x);
int TPEPGUramModifyLoadValField(TPE_PG pg, UINT addr, LOAD_FIELD field ,UINT loadval);
int TPEPGSetCgPre(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGSetCgCmp(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGSetCgCtr(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPEPGSetCgMsk(TPE_PG pg, TPE_CG cg, UINT z, UINT y, UINT x); 
int TPESetDgramOut(TPE_PG pg, TPE_DG dg, UINT address, UINT word);
int TPESetLoopCounter(TPE_PG pg, TPE_LC lc, UINT loop_cnt);

/*
 * fail processions interface
 */
int TPEReadIOFailMask(UINT *mask);
int TPEReadTotalFailCount(UINT *totfcnt);
int TPEEcrTotFailBit(TPE_PG tpe_pg,UINT dut_width,UINT *totfailbit);
int TPEGetEcrFailBit(TPE_PG pg,UINT dut_width,UINT *fcnt);

/*
 * PG SRAM interface
 */
int TPEWriteDbmData(TPE_PG pg,UINT dutWdth,UINT absolute_addr,UINT data);
int TPEGetDbmData(TPE_PG pg,UINT dutWdth,UINT absolute_addr,UINT *data);
int TPEGetEcrData(TPE_PG pg, UINT dutWdth,UINT absolute_addr,UINT *data);
int TPEWriteEcrData(TPE_PG tpe_pg,UINT dutWdth,UINT phy_addr,UINT data);
int TPEClearEcrAll(TPE_PG tpe_pg);
int TPEClearEcrDev(TPE_PG tpe_pg);
int TPEClearEcr(TPE_PG tpe_pg,int dut_wdth, int XSize, int YSize) ;

/*
 * PG BlockByPassRam interface
 */
int TPEClearBRam(BRAM_ID ramId, INT startAddr, INT endAddr);


#endif /* tpe_PG_H_ */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
