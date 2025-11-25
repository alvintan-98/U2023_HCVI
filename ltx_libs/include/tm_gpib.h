#ifndef TM_GPIB_H
#define TM_GPIB_H
/* 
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
 *  99-12-10   gjr  moved structs to different file so they could be
 *                  included without getting clashes from defines.
 *  97-09-11   pk   created from tmu_gpib.h
 */  

#ifdef VXWORKS
#ifndef __INCwdLibh
#include "wdLib.h"
#endif
#endif	/* VXWORKS */

#include "include/tm_gpib_structs.h"

#define TM_DBG_GPIB	     RES_DBG_BIT8    /* 0x4000, from tm_macros.h */

#ifdef DEBUG
#define DEBUG_GPIB_(a)      if (debug_flag & TM_DBG_GPIB) \
                a
#else
#define DEBUG_GPIB_(a)		/* a */
#endif

#define TM_MAX_GPIB_CMD_LENGTH	256
		

#define RD_GPIB_STATUS0(_dev)	(_dev->myHdr.rd_gpib->status_0)
#define RD_GPIB_STATUS1(_dev)	(_dev->myHdr.rd_gpib->status_1)
#define RD_GPIB_IN(_dev)	(_dev->myHdr.rd_gpib->in)

#define RD_GPIB_MASK0(_dev) 	(_dev->myHdr.wr_gpib->mask_0)
#define RD_GPIB_MASK1(_dev) 	(_dev->myHdr.wr_gpib->mask_1)

#define WR_GPIB_ADDR_STAT(_dev,_data) \
	_dev->myHdr.wr_gpib->addr_status = _data;

#define WR_GPIB_ADDR(_dev,_data) \
	_dev->myHdr.wr_gpib->addr = _data;

#define WR_GPIB_OUT(_dev,_data) \
	_dev->myHdr.wr_gpib->out = _data;

#define WR_GPIB_AUX_CMD(_dev,_data) \
	_dev->myHdr.wr_gpib->aux_cmd = _data;

#define WR_GPIB_SER_POLL(_dev,_data) \
	_dev->myHdr.wr_gpib->serial_poll = _data;

#define WR_GPIB_MASK0(_dev,_data) \
	_dev->myHdr.wr_gpib->mask_0 = _data;

#define WR_GPIB_MASK1(_dev,_data) \
	_dev->myHdr.wr_gpib->mask_1 = _data;



#define GPIB_SIM_ID (2561 << 4) | 0
#define GPIB_BASE_ADDR 0x9d0040
#define STS_OK 0
#define GPIB_OK	STS_OK
#define GPIB_ERR 1

/*Auxiliary Commands*/

#ifdef STUPID_IDIOT_HARDWARE_ENGINEERS_WHO_DONT_KNOW_THE_IMPACT_OF_THEIR_MISDEEDS
#define SWRST 0x8000    /* software reset              */
#define SWRSTC 0x0000    /* clear software reset        */
#define FEOI  0x0800    /* send EOI with next byte     */
#define LON 0x8900    /* listen only                 */
#define LONC 0x0900    /* clear listen only           */
#define TON 0x8A00    /* talk only                   */
#define TONC 0x0A00    /* clear talk only             */
#define GTS 0x0B00    /* go to standby               */
#define IFC 0x8F00    /* send interface clear        */
#define IFCC 0x0F00    /* clear send interface clear  */
#define REN 0x9000    /* send remote enable          */
#define RDIS 0x1000    /* clear send remote enable    */
#define TCS 0x0D00    /* take control synchronously  */
#define TCA 0x0C00    /* take control asynchronously */ 
#define NBAF 0x0500   /*new byte avail false*/


#define CHIP_RESET 0x1c00
#define RHDF 0x0200 /*release hold off*/

#define SW7210 0x9900
#define PAGE_IN_7210_AUXMR 0x5000
#define MICR 0x8100
#define SW9914 0x1500
#define PAGE_IN_ACCR 0x9f00
#define CLEAR_PAGE_IN 0x9c00
/* CLOCK_FREQ = ICR | 20MHZ */
#define CLOCK_FREQ 0x2a00
#define HDFE 0x8400 /*hold off on end*/
#define VSTDL 0x9700
#define STDL 0x9500
#define DAI 0x9300 /*disable interrupts*/

#else	/* STUPID_IDIOT_HARDWARE_ENGINEERS_WHO_DONT_KNOW_THE_IMPACT_OF_THEIR_MISDEEDS */
#define SWRST 0x0080    /* software reset              */
#define SWRSTC 0x0000    /* clear software reset        */
#define FEOI  0x0008    /* send EOI with next byte     */
#define LON 0x0089    /* listen only                 */
#define LONC 0x0009    /* clear listen only           */
#define TON 0x008A    /* talk only                   */
#define TONC 0x000A    /* clear talk only             */
#define GTS 0x000B    /* go to standby               */
#define IFC 0x008F    /* send interface clear        */
#define IFCC 0x000F    /* clear send interface clear  */
#define REN 0x0090    /* send remote enable          */
#define RDIS 0x0010    /* clear send remote enable    */
#define TCS 0x000D    /* take control synchronously  */
#define TCA 0x000C    /* take control asynchronously */ 
#define NBAF 0x0005   /*new byte avail false*/


#define CHIP_RESET 0x001c
#define RHDF 0x0002 /*release hold off*/

#define SW7210 0x0099
#define PAGE_IN_7210_AUXMR 0x0050
#define MICR 0x0081
#define SW9914 0x0015
#define PAGE_IN_ACCR 0x009f
#define CLEAR_PAGE_IN 0x009c
/* CLOCK_FREQ = ICR | 20MHZ */
#define CLOCK_FREQ 0x002a
#define HDFE 0x0084 /*hold off on end*/
#define VSTDL 0x0097
#define STDL 0x0095
#define DAI 0x0093 /*disable interrupts*/

#endif	/* STUPID_IDIOT_HARDWARE_ENGINEERS_WHO_DONT_KNOW_THE_IMPACT_OF_THEIR_MISDEEDS */
/*Multiline Interface Commands*/

#define GET 0x08    /* group execute trigger       */

#define SDCL 0x04    /* select device clear         */
#define DCL 0x14    /* device clear                */

#define UNL 0x3F    /* unlisten                    */
#define UNT 0x5F    /* untalk                      */

#define SPE 0x18
#define SPD 0x19

#define TAG 0x40
#define LAG 0x20
#define ADDR_BITS 0x1f /*valid address bits*/

                                                                  
/*************************  Register Masks  ************************/

#define SRQ 0x0002
#define BI 0x0020
#define BO 0x0010 
#define GPIBEOS 0x0008
#define ERR 0x0040
#define EOI 0x0008


#endif /* ifdef TM_GPIB_H */
