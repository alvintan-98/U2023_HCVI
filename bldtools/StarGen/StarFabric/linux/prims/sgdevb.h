#ifndef __SGDEVB_H__
#define __SGDEVB_H__
/*
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  
 *  02111-1307, USA.
 */
/*
 * @(#)$RCSfile: sgdevb.h,v $ $Revision: 1.11 $ (StarGen) $Date: 2002/01/08 17:07:58 $
 */

#include "sgcommon.h"

/* StarGen swtich device -- Bahama */
/* HW rev. 0 */
#define BAHAMA_NUM_TABLES 2     /* event, semaphore */

#define BAHAMA_NUM_EVENT_PATH_TABLE_ENTRIES      4
#define BAHAMA_NUM_SEMAPHORE_ENTRIES             8

/* BAHAMA SGF Unit defines */
#define BAHAMA_SGF_POLLING_DELAY         15
#define BAHAMA_SGF_MASK_DONE_BIT         0x4
#define BAHAMA_SGF_MASK_NSNT_BIT         0x8
#define BAHAMA_SGF_MASK_EXIT_LINK_BITS   0xE00
#define BAHAMA_SGF_SHIFT_EXIT_LINK       9

/*
 * Bahama register definitions. these need to be somewhat 
 * terse and consise, but understandable. Below are some of
 * the abreviations that are used: 
 * B = Bahama, PMT = Port Map Table,
 * MCGT = MultiCast Group Table, SEM = semaphores,
 * PP = Path Protection, PST = Port State Table,
 * LST = Link State Table, EPT = Event Path Table,
 * EV = Event, PIN = Path Invalidation, 
 * SPC = Star Protocol Configuration,
 * SGF = Software Generated Frame, CRDT = Credit
 */
/* Star Protocol Configuration Header */
#define BSPC            0
/* Link State Table */
#define BLST            0x0200
#define BLSTENTSIZE     (4*16)
#define BLSTNUMENT      6
#define BLSTCNTLSTAT(x) (BLST + (x * BLSTENTSIZE) + 0x00)
#define BLSTADJFID(x)  (BLST + (x * BLSTENTSIZE) + 0x04)
#define BLSTERRCNT1(x)  (BLST + (x * BLSTENTSIZE) + 0x08)
#define BLSTFRMCNT(x)   (BLST + (x * BLSTENTSIZE) + 0x0C)
#define BLSTLINCNT(x)   (BLST + (x * BLSTENTSIZE) + 0x10)
#define BLSTEFRMCNT(x)  (BLST + (x * BLSTENTSIZE) + 0x14)
#define BLSTMHIAWCRDT(x)(BLST + (x * BLSTENTSIZE) + 0x18)
#define BLSTPHAWCRDT(x) (BLST + (x * BLSTENTSIZE) + 0x1C)
#define BLSTNTWCRDT03(x)(BLST + (x * BLSTENTSIZE) + 0x20)
#define BLSTNTWCRDT47(x)(BLST + (x * BLSTENTSIZE) + 0x24)
#define BLSTPHIRCRDT(x) (BLST + (x * BLSTENTSIZE) + 0x28)
#define BLSTNTRCRDT07(x)(BLST + (x * BLSTENTSIZE) + 0x2C)
#define BLSTDPSBCNT(x)  (BLST + (x * BLSTENTSIZE) + 0x30)
#define BLSTDLCRDT03(x) (BLST + (x * BLSTENTSIZE) + 0x34)
#define BLSTDLCRDT47(x) (BLST + (x * BLSTENTSIZE) + 0x38)
#define BLSTDLCRDT89(x) (BLST + (x * BLSTENTSIZE) + 0x3C)
/* Port State Table */
#define BPST            0x0380
#define BPSTENTSIZE     (4*2)
#define BPSTP2LM(x)     (BPST + (x * BPSTENTSIZE) + 0x00)
#define BPSTPSTAT(x)    (BPST + (x * BPSTENTSIZE) + 0x04)
/* reserved             0x03B0-0x03FF */
/* Chip Event Table (Short aligned) */
#define BCET            0x0400
#define BCETENTSIZE     (2)
#define BCETNUMENT      32
#define BCETENT(x)      (BCET + (x * BCETENTSIZE))
/* reserved             0x0440-0x047F */
/* Event Path Table */
#define BEPT            0x0480
#define BEPTENTSIZE     (4)
#define BEPTNUMENT      4
#define BEPTENT(x)      (BEPT + (x * BEPTENTSIZE))
/* reserved             0x0490-0x049F */
/* Event Mask */
#define BEVMSKNUMMASK   3
/* Event Mask Write 1 to clear */
#define BEVMSKCLR0      0x04A0
#define BEVMSKCLR1      0x04A4
#define BEVMSKCLR2      0x04A8
/* reserved             0x04AC-0x04BF */
/* Event Mask Write 1 to set */
#define BEVMSKSET0      0x04C0
#define BEVMSKSET1      0x04C4
#define BEVMSKSET2      0x04C8
/* reserved             0x04CC-0x04DF */
/* Raw Event Status */
#define BREVSTAT0       0x04E0 
#define BREVSTAT1       0x04E4
#define BREVSTAT2       0x04E8
/* reserved             0x04EC-0x04FF */
/* Event Status */
#define BEVSTAT0        0x0500 
#define BEVSTAT1        0x0504
#define BEVSTAT2        0x0508
/* reserved             0x050C-0x051F */
/* Event Dispatch Control */
#define BEVDISPCNTRL    0x0520
/* reserved             0x0524-0x07FF */
/* Port Map Table */
#define BPMT            0x0800
#define BPMTENTSIZE    (4*8)
#define BPMTNUMENT      6
#define BPMTBCONCMD(x)  (BPMT + (x * BPMTENTSIZE) + 0x0)
#define BPMTSSP(x)      (BPMT + (x * BPMTENTSIZE) + 0x4)
#define BPMTIOLIMBASE(x)(BPMT + (x * BPMTENTSIZE) + 0x8)
#define BPMTMEMLIMBASE(x)(BPMT + (x * BPMTENTSIZE) + 0xC)
#define BPMTPFLIMBASE(x)(BPMT + (x * BPMTENTSIZE) + 0x10)
#define BPMTPFHI(x)     (BPMT + (x * BPMTENTSIZE) + 0x14)
#define BPMTPFLO(x)     (BPMT + (x * BPMTENTSIZE) + 0x18)
#define BPMTIOHILO(x)   (BPMT + (x * BPMTENTSIZE) + 0x1C)
/* Software Generated Frames */
#define BSGFFRAME       0x08C0
#define BSGFNUMLINE     1
#define BSGFLINESIZE    3

/* reserved             0x08D0-0x8D7 */
/* SGF destination hi and lo addr, control, bytes rcv */
#define BSGFCNTRLSTAT   0x08E0
/* reserved             0x08E4 */
/* scratch registers */
#define BSCRATCHBASE    0x08E8
#define BSCRATCHNUMENT 2
#define BSCRATCHENTSIZE 4
#define BSCRATCH(x)     (BSCRATCHBASE + (x * BSCRATCHENTSIZE))
/* reserved             0x08F0-0x090F */
/* Register Path Protection */
#define BREGPP          0x0910
#define BREGPPENTSIZE   4
#define BREGPPNUMENT    4
#define BREGPPENT(x)    (BREGPP + (x * BREGPPENTSIZE))
/* reserved             0x0920-0x092B */
/* Chip Control */
#define BCHIPCNTRL0     0x092C
/* LED Control */
#define BLEDCNTRL       0x0930
/* reserved             0x0934-0x9FF */
/* P2P bridge configuration space */
#define BBRIDGECFG      0x0A00
/* MultiCast Group Table */
#define BMCGT           0x0B00
#define BMCGTNUMENT     32
#define BMCGTENTSIZE    4
#define BMCGTENT(x)     (BMCGT + (x * BMCGTENTSIZE))
/* reserved             0x0B80-0x0BFF */
/* semaphores */
#define BSEM            0x0C00
#define BSEMENTSIZE     (4*8)
#define BSEMNUMENT      2
#define BSEMCLR(x)      (BSEM + (x * BSEMENTSIZE) + 0x00)
#define BSEMSET(x)      (BSEM + (x * BSEMENTSIZE) + 0x04)
#define BSEMDEC(x)      (BSEM + (x * BSEMENTSIZE) + 0x08)
#define BSEMINC(x)      (BSEM + (x * BSEMENTSIZE) + 0x0C)
#define BSEMRES0(x)     (BSEM + (x * BSEMENTSIZE) + 0x10)
#define BSEMINC0(x)     (BSEM + (x * BSEMENTSIZE) + 0x14)
#define BSEMRES1(x)     (BSEM + (x * BSEMENTSIZE) + 0x18)
#define BSEMINCN0(x)    (BSEM + (x * BSEMENTSIZE) + 0x1C)
/* reserved             0x0C40-0x0EFF */
/* diagnostic registers */
#define BDIAGREG        0x0F00
/*  device specific elp ID's */ 
#define SG_SPC_ELPID_ST         0x80000001
#define SG_SPC_ELPID_PT         0x80000002
#define SG_SPC_ELPID_SCT        0x80000004
#define SG_SPC_ELPID_SGF        0x80000007

/* soft struct offset */
#define SG_SPC_SW_ELPINDEX_ST           0     
#define SG_SPC_SW_ELPINDEX_PT           1     
#define SG_SPC_SW_ELPINDEX_SCT          2     
#define SG_SPC_SW_ELPINDEX_SGF          3     
#define SG_NUM_RMAP_DEVDEP_MAX          6
#define SG_NUM_ELP_DEVDEP_MAX           5
#define NUM_PATH_BARS                   4

typedef struct _BAHAMA_devdep {
     sg_spc_elp_t elp[SG_NUM_ELP_DEVDEP_MAX];
} BAHAMA_devdep_t;


/*
 */
#endif  /* __SGDEVB_H__ */
