#ifndef TM_GPIB_STRUCTS_H
#define TM_GPIB_STRUCTS_H
/*********************************************************************************
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  tm_gpib.h -- top level header file interface to the TM generic GPIB driver
 *
 *	This source file is the property of LTX corporation.
 *
 *		Copyright 1998, LTX Corporation
 *
 * Revision History:
 *
 *  99-12-10   gjr  moved structs here from tm_gpib.h
 *********************************************************************************
 */  

#include "include/ltx_std.h"

#ifdef VXWORKS
#ifndef __INCwdLibh
#include "wdLib.h"
#endif
#endif	/* VXWORKS */

/* now, on to all the driver internal stuff */    


typedef struct
    {
    WORD  status_0	ALIGN_WORD;     /* 0x00 */
    WORD  status_1	ALIGN_WORD;     /* 0x02 */
    WORD  addr_status	ALIGN_WORD;     /* 0x04 */
    WORD  bus_status	ALIGN_WORD;     /* 0x06 */
    WORD  addr		ALIGN_WORD;     /* 0x08 */
    WORD  pad		ALIGN_WORD;     /* 0x0A */
    WORD  cmd_pass_thru	ALIGN_WORD;	/* 0x0C */
    WORD  in		ALIGN_WORD;     /* 0x0E */
    } TM_GPIB_RD_REGS;





typedef struct
    {
    WORD  mask_0	ALIGN_WORD;     /* 0x00 */
    WORD  mask_1	ALIGN_WORD;     /* 0x02 */
    WORD  addr_status	ALIGN_WORD;     /* 0x04 */
    WORD  aux_cmd	ALIGN_WORD;     /* 0x06 */
    WORD  addr		ALIGN_WORD;	/* 0x08 */
    WORD  serial_poll	ALIGN_WORD;     /* 0x0A */
    WORD  par_poll	ALIGN_WORD;     /* 0x0C */
    WORD  out		ALIGN_WORD;     /* 0x0E */
    } TM_GPIB_WR_REGS;





typedef struct
    {
    OLD_BOOL		valid		ALIGN_WORD;
    OLD_BOOL		left_head	ALIGN_WORD;
    TM_GPIB_WR_REGS	gpib_shdw	ALIGN_WORD;
    } TM_GPIB_STATE;





typedef struct
    {
    TM_GPIB_STATE   *cur_state 		ALIGN_WORD;
    TM_GPIB_STATE   *cur_a_state 	ALIGN_WORD;
    TM_GPIB_STATE   *cur_b_state 	ALIGN_WORD;
    TM_GPIB_WR_REGS *wr_gpib		ALIGN_WORD;
    TM_GPIB_RD_REGS *rd_gpib		ALIGN_WORD;
    } TM_GPIB_HDR;





typedef struct
    {
    INT 	myChan		ALIGN_WORD;
    TM_GPIB_HDR myHdr		ALIGN_WORD;
#ifdef VXWORKS	
    WDOG_ID	myWd		ALIGN_WORD;
#else	/* VXWORKS */
    LWORD	myWd		ALIGN_WORD;
#endif	/* VXWORKS */	
    OLD_BOOL	myTimerExpired	ALIGN_WORD;	/* set by watchDog timer routine if the timer
						 *	expires before wdCancel() call
						 */
    } TM_GPIB_DEVICE;





typedef struct
    {
    INT maxDevices		ALIGN_WORD;
    INT numDevices		ALIGN_WORD;
    TM_GPIB_DEVICE **devList	ALIGN_WORD;
    INT ticksPerSecond		ALIGN_WORD;
    INT timeOut			ALIGN_WORD;
    } TM_GPIB_MASTER;





typedef struct
    {
    TM_GPIB_WR_REGS gpib	ALIGN_WORD;
    WORD flash_page_reg		ALIGN_WORD;
    WORD pacemaker_connect_reg	ALIGN_WORD;
    WORD id			ALIGN_WORD;
    } TM_GPIB_BOARD_REG;



/* place globally required definitions here */
#ifdef _LTX_CXX
extern "C"
	{
#endif
extern TM_GPIB_MASTER *tmGpibList;

extern OLD_BOOL tmGpibCreate(INT maxChannels);
extern TM_GPIB_DEVICE *tmGpibCreateDev(INT channel, VOID *baseAdrs);

extern INT tmGpibWrite(TM_GPIB_DEVICE *dev, WORD addr, TEXT *buf, LWORD cc, WORD eoi);
extern INT tmGpibRead(TM_GPIB_DEVICE *dev, WORD addr, TEXT *buf, LWORD cc, WORD eoi);
extern INT tmGpibSpoll(TM_GPIB_DEVICE *dev, WORD addr, TEXT *spb);
extern INT tmGpibInit(TM_GPIB_DEVICE *dev);
extern INT tmGpibSdcl(TM_GPIB_DEVICE *dev, WORD addr);
extern INT tmGpiSsrq(TM_GPIB_DEVICE *dev);
extern WORD tmGpibGetId(TM_GPIB_DEVICE *dev);
extern INT tmGpibUntUnl(TM_GPIB_DEVICE *dev) ;
extern INT tmGpibRemEnable(TM_GPIB_DEVICE *dev) ;
extern INT tmGpibRemDisable(TM_GPIB_DEVICE *dev) ;
extern INT tmGpibTimeout(TM_GPIB_DEVICE *dev, FLOAT timeout) ;
extern INT tmGpibGlblDcl(TM_GPIB_DEVICE *dev) ;
    
#ifdef _LTX_CXX
	}
#endif

#endif /* ifdef TM_GPIB_STRUCTS_H */
