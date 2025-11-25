#ifndef __SGDEVA_H__
#define __SGDEVA_H__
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
 * @(#)$RCSfile: sgdeva.h,v $ $Revision: 1.53.2.1 $ (StarGen) $Date: 2003/01/10 21:30:21 $
 */

#include "sgcommon.h"
#include "sgpci.h"
#include "sgresrc.h"
#include "sgdevgen.h"

/* StarGen Edge device -- Star-PCI Bridge -- Aruba */
/* HW rev. 0 */
#define ARUBA_NUM_SEGMENT_TABLES                4
#define ARUBA_NUM_TABLES 9      /* 4 seg, 1 path,src,dst,evnt,sem (5 more) */
#define ARUBA_CHAN_255_CSR_OFFSET               0x4000
/* Aruba needs to have 16K added to connection handle when accessed in channel 255 space */
#define ARUBA_FIXUP_OFFSET(LocalFid, SourceFid, Sgdev) \
     Sgdev->sw_spc.elp_list[SG_SPC_SW_ELPINDEX_CSR].offset  


#define ARUBA_NUM_SEGMENT_TABLE_ENTRIES         256
#define ARUBA_NUM_PATH_TABLE_ENTRIES            128
#define ARUBA_NUM_SOURCE_CHANNEL_ENTRIES        8
#define ARUBA_NUM_DESTINATION_CHANNEL_ENTRIE    8
#define ARUBA_NUM_EVENT_PATH_TABLE_ENTRIES      4
#define ARUBA_NUM_SEMAPHORE_ENTRIES             8

/* ARUBA Path Table defines */
#define ARUBA_MIN_TC_PTE_LOOKUP 3
#define ARUBA_INVALID_PTE_INDEX (ARUBA_NUM_PATH_TABLE_ENTRIES+1)
#define ARUBA_SIZEOF_TURN       3
#define ARUBA_GET_PTE_TURNS(Fid_turn_spec) \
                (SG_GET_TURNS(Fid_turn_spec) >> SG_SIZEOF_TURN);

/* ARUBA Segment Table defines */
/* STE Low 32-bits */
#define ARUBA_INVALID_STE_INDEX         (ARUBA_NUM_SEGMENT_TABLE_ENTRIES + 1)
#define ARUBA_STE_COS_MASK              0x7
#define ARUBA_STE_COS_SHIFT             25      /* <27:23> */
#define ARUBA_STE_SRC_EN_MASK           0x01
#define ARUBA_STE_SRC_EN_SHIFT          24      /* <24>    */
/* SG_TURN_MASK */
#define ARUBA_STE_LAST_TURN_SHIFT       19      /* <21:19> */
/* SG_TURN_MASK */
#define ARUBA_STE_TURN_0_SHIFT          16      /* <18:16> */
#define ARUBA_STE_EXIT_PORT_MASK        0x1
#define ARUBA_STE_EXIT_PORT_SHIFT       12      /* <12>    */
#define ARUBA_STE_PATH_LENGTH_MASK      0x0F
#define ARUBA_STE_PATH_LENGTH_SHIFT     8       /* <11:8>  */
#define ARUBA_STE_PTE_MASK              0x7F
#define ARUBA_STE_PTE_SHIFT             0       /* <7:0>   */

/* ARUBA SGF Unit defines */
#define ARUBA_SGF_POLLING_DELAY         15
#define ARUBA_SGF_MASK_DONE_BIT         0x4
#define ARUBA_SGF_MASK_NSNT_BIT         0x8
#define ARUBA_SGF_MASK_COMPSTAT_BITS    0xF0
#define ARUBA_SGF_SHIFT_COMPSTAT        4
#define ARUBA_SGF_MASK_EXIT_LINK_BITS   0x200
#define ARUBA_SGF_SHIFT_EXIT_LINK       9
#define ARUBA_SGF_MASK_WADIS            0x10000
#define ARUBA_SGF_POS_ACK               0
#define ARUBA_SGF_BW_UNAVAIL            1
#define ARUBA_SGF_GRP_UNAVAIL           2
#define ARUBA_SGF_PORT_FAIL             3



/* Macros to create 32-bit, STE reg. values given a completed path spec */
#define ARUBA_SRC_EN_FLAG       0x1
#define ARUBA_SRC_EN_MASK       (SG_SRC_TRANSLATION | SG_SRC_USE_CHANNEL | SG_SRC_PRED_RD_AMT | SG_SRC_WR_ACK)
#define ARUBA_SRC_EN(Path_spec) ((Path_spec->src.flags & ARUBA_SRC_EN_MASK) ? 1 : 0)

/* if not defined below, then function in sgdeva.c 
 * *** NOTE ***
 *  -> The following macro will not work for ch255 connections
 *     to EMUs for write-messaging.
 */
#ifdef _SG_DEFINE_AS_MACRO_
#define ARUBA_STE_LOW_SETUP(Path_spec, Pte_index)                       \
        ( ((Path_spec->CoS & ARUBA_STE_COS_MASK)                        \
                                        << ARUBA_STE_COS_SHIFT) |       \
          ((ARUBA_SRC_EN(Path_spec) & ARUBA_STE_SRC_EN_MASK)            \
                                        << ARUBA_STE_SRC_EN_SHIFT) |    \
          ((SG_GET_TURN(Path_spec->u0.turn_path,                \
                        (SG_GET_TC(Path_spec->u0.turn_path) - 1)))      \
                                        << ARUBA_STE_LAST_TURN_SHIFT) | \
          (SG_GET_TURN(Path_spec->u0.turn_path,0)               \
                                        << ARUBA_STE_TURN_0_SHIFT) |    \
          ((SG_GET_EXIT_PORT(Path_spec->u0.turn_path) & ARUBA_STE_EXIT_PORT_MASK) \
                                        << ARUBA_STE_EXIT_PORT_SHIFT) | \
          (( ((Path_spec->dst.channel == 255) && \
	      (((sg_dev_t*)(Path_spec->dst.sg_dev))->sw_spc.hdr.vid == 0xFFFFFFFF)) ? \
	       ( 7 - SG_GET_TC(Path_spec->u0.turn_path)) :  \
                         SG_GET_TC(Path_spec->u0.turn_path)) << ARUBA_STE_PATH_LENGTH_SHIFT) | \
          ((Pte_index & ARUBA_STE_PTE_MASK) << ARUBA_STE_PTE_SHIFT) )
#else /* a function in sgdeva.c */
#define ARUBA_STE_LOW_SETUP ARUBA_ste_low_setup
#endif


/* STE High 32-bits */
#define ARUBA_STE_MSB_ADDR_MASK         0x01FF
#define ARUBA_STE_MSB_ADDR_SHIFT        16      /* <24:16> */
#define ARUBA_STE_DEST_CH_MASK          0x0FF
#define ARUBA_STE_DEST_CH_SHIFT         8       /* <15:8>  */
#define ARUBA_STE_SRC_CH_MASK           0x07
#define ARUBA_STE_SRC_CH_SHIFT          0       /* <2:0>   */
#define ARUBA_STE_HIGH_SETUP(Path_spec, Msb_addr)                                       \
        ( ((Msb_addr & ARUBA_STE_MSB_ADDR_MASK) \
                                        << ARUBA_STE_MSB_ADDR_SHIFT) |  \
          ((Path_spec->dst.channel & ARUBA_STE_DEST_CH_MASK)                    \
                                        << ARUBA_STE_DEST_CH_SHIFT) |   \
          ((Path_spec->src.channel & ARUBA_STE_SRC_CH_MASK)                     \
                                        << ARUBA_STE_SRC_CH_SHIFT) )

#define ARUBA_MCAST_STE_LOW_SETUP(make_group)                                               \
        ( (make_group->mcast_group_num) |                                                   \
          (SG_COS_MULTICAST << ARUBA_STE_COS_SHIFT) )
#define ARUBA_MCAST_STE_HIGH_SETUP(dest_channel, msb_addr)                                     \
        ( ((dest_channel & ARUBA_STE_DEST_CH_MASK) << ARUBA_STE_DEST_CH_SHIFT) | \
          ((msb_addr & ARUBA_STE_MSB_ADDR_MASK) << ARUBA_STE_MSB_ADDR_SHIFT) )

/* #define SG_MCAST_DEVDEP_STATE_MASK    0xff000000 from sgmcast.h */
#define ARUBA_MCAST_STE_RALLOC_DONE      0x01000000

/* definitions for use of sg_mcast_t.src_non_arch fields */
#define ARUBA_BAR_INDEX   0
#define ARUBA_STE_INDEX   1
#define ARUBA_SRC_CHANNEL 2
#define ARUBA_NUM_STES    3
/* 
 * Aruba event registers, these registers are defined in the protocol but
 * are really chip specific. 
 */

/* chip event table */
#define CETE_SETUP(DestInd, ESend, ELocal, BesAddr) \
        ((DestInd & 0x3) | ((ESend & 1) << 6) | ((ELocal & 1) << 7) | ((BesAddr & 0x7F) << 8))
/* signal event table */
#define SETE_SETUP(DestInd, BesAddr) \
        ((DestInd & 0x3) | ((BesAddr & 0x7F) << 8))
/* event path table */
#define EPTE_SETUP(EPath, ECoS, EOutPort, Valid) \
        ((EPath & 0x1FFFFF) | ((ECoS & 7) << 21) | ((EOutPort & 1) << 24) | ((Valid & 1) << 31))

/* event status bits for DWORD 0 */
#define ARUBA_EV_PORT_0_DOWN            0x00000001
#define ARUBA_EV_PORT_1_DOWN            0x00000002
#define ARUBA_EV_LINK_0_DOWN            0x00000004
#define ARUBA_EV_LINK_1_DOWN            0x00000008
#define ARUBA_EV_LINK_0_FRAGILE         0x00000010
#define ARUBA_EV_LINK_1_FRAGILE         0x00000020
#define ARUBA_EV_LINK_0_UP              0x00000040
#define ARUBA_EV_LINK_1_UP              0x00000080
#define ARUBA_EV_LINK_0_CRC_WRAP        0x00000100
#define ARUBA_EV_LINK_0_8B10B_WRAP      0x00000200
/* reserved                             0x00000400 */
#define ARUBA_EV_LINK_0_FRAME_WRAP      0x00000800
#define ARUBA_EV_LINK_0_LINE_WRAP       0x00001000
#define ARUBA_EV_LINK_0_EMPTY_WRAP      0x00002000
#define ARUBA_EV_LINK_1_CRC_WRAP        0x00004000
#define ARUBA_EV_LINK_1_8B10B_WRAP      0x00008000
/* reserved                             0x00010000 */
#define ARUBA_EV_LINK_1_FRAME_WRAP      0x00020000
#define ARUBA_EV_LINK_1_LINE_WRAP       0x00040000
#define ARUBA_EV_LINK_1_EMPTY_WRAP      0x00080000
/* reserved                             0x00100000 */
/* reserved                             0x00200000 */
#define ARUBA_EV_DST_CHN_RANGE          0x00400000
#define ARUBA_EV_DST_CHN_PATH           0x00800000
#define ARUBA_EV_INVALID_CHN            0x01000000
#define ARUBA_EV_INVERSE_DECODE         0x02000000
#define ARUBA_EV_FAB_SPECIAL_CYCLE      0x04000000
#define ARUBA_EV_SGF_DONE               0x08000000
#define ARUBA_EV_EVENT_OVERRUN          0x10000000
#define ARUBA_EV_PORT_MAP               0x20000000
/* reserved                             0x40000000 */
/* reserved                             0x80000000 */

/* event status bits for DWORD 1 */
#define ARUBA_EV_SERR_ADDR_PARITY       0x00000001
#define ARUBA_EV_SERR_MASTER_ABORT      0x00000002
#define ARUBA_EV_SERR_TARGET_ABORT      0x00000004
#define ARUBA_EV_SERR_WRITE_PARITY      0x00000008
#define ARUBA_EV_SERR_TARGET_TIMER      0x00000010
#define ARUBA_EV_SERR_FRAME_TIMER       0x00000020
#define ARUBA_EV_SERR_DELAY_TIMER       0x00000040
/* reserved                             0x00000080 */
#define ARUBA_EV_PCI_DATA_PARITY        0x00000100
#define ARUBA_EV_PCI_SIGNAL_SERR        0x00000200
#define ARUBA_EV_PCI_RCV_MASTER_ABORT   0x00000400 
#define ARUBA_EV_PCI_RCV_TARGET_ABORT   0x00000800
#define ARUBA_EV_PCI_SIGNAL_TARGET_ABORT 0x00001000
#define ARUBA_EV_PCI_MASTER_DATA_PARITY 0x00002000
#define ARUBA_EV_PCI_RCV_SERR           0x00004000
#define ARUBA_EV_PCI_MASTER_DISCARD     0x00008000
#define ARUBA_EV_SRC_CHN_0_RANGE_ERROR  0x00010000 
#define ARUBA_EV_SRC_CHN_1_RANGE_ERROR  0x00020000
#define ARUBA_EV_SRC_CHN_2_RANGE_ERROR  0x00040000
#define ARUBA_EV_SRC_CHN_3_RANGE_ERROR  0x00080000
#define ARUBA_EV_SRC_CHN_4_RANGE_ERROR  0x00100000 
#define ARUBA_EV_SRC_CHN_5_RANGE_ERROR  0x00200000 
#define ARUBA_EV_SRC_CHN_6_RANGE_ERROR  0x00400000
#define ARUBA_EV_SRC_CHN_7_RANGE_ERROR  0x00800000
#define ARUBA_EV_INVALID_SEGMENT        0x01000000
#define ARUBA_EV_NO_XACTION_NUMBER      0x02000000
/* reserved                             0x04000000 */
#define ARUBA_EV_NO_PORT_1              0x08000000
#define ARUBA_EV_PROVISION_PARITY       0x10000000
#define ARUBA_EV_MULTICAST_DIST         0x20000000
/* reserved                             0x40000000 */
/* reserved                             0x80000000 */

#define BAR0_PAGES                      8

/*
 * Aruba register definitions. these need to be somewhat 
 * terse and consise, but understandable. Below are some of
 * the abreviations that are used: 
 * A = Aruba, DB = doorbell, PMT = Port Map Table,
 * MCGT = MultiCast Group Table, SEM = semaphores,
 * PP = Path Protection, PST = Port State Table,
 * LST = Link State Table, CET = Chip Event Table, 
 * SET = Signal Event Table, EPT = Event Path Table,
 * EV = Event, PIN = Path Invalidation, EMU = Event Message Unit,
 * SPC = Star Protocol Configuration, SGF = Software Generated Frame,
 * SCT = Source Channel Table, DCT = Destination Channel Table,
 * PT = Path Table, ST = Segment Table, CRDT = Credit
 */
/* These are the Star Protocol Headers */
#define ASPC            0x0     /* based on channel 255 */

/* all these are based on CSR ELP */
#define ACHIPCNTRL0     0x0
#define ACHIPCNTRL1     0x4
#define ALEDCNTRL       0x8
/* reserved             0xC */
/* scratch registers */
#define ASCRATCHBASE    0x10
#define ASCRATCHENTSIZE 4
#define ASCRATCHNUMENT  8
#define ASCRATCH(x)     (ASCRATCHBASE + (x * ASCRATCHENTSIZE))
/* reserved             0x30-0x53 */
/* doorbells */
#define ADBCLRIRQ       0x54
#define ADBCLRIRQMSK    0x58
#define ADBSETIRQ       0x5C
#define ADBSETIRQMSK    0x60
/* reserved             0x64-0xFF */
#if 1
/* Port Map Table */
#define APMT            0x100
#define APMTENTSIZE     (4*8)
#define APMTNUMENT      2
#define APMTBCNTLCMD(x) (APMT + (x * APMTENTSIZE) + 0x0)
#define APMTSSP(x)      (APMT + (x * APMTENTSIZE) + 0x4)
#define APMTIOLIMBASE(x)(APMT + (x * APMTENTSIZE) + 0x8)
#define APMTMEMLIMBASE(x)(APMT + (x * APMTENTSIZE) + 0xC)
#define APMTPFLIMBASE(x)(APMT + (x * APMTENTSIZE) + 0x10)
#define APMTPFHI(x)     (APMT + (x * APMTENTSIZE) + 0x14)
#define APMTPFLO(x)     (APMT + (x * APMTENTSIZE) + 0x18)
#define APMTIOHILO(x)   (APMT + (x * APMTENTSIZE) + 0x1C)/* Offsets in SPC Link State Table */
/* reserved             0x140-0x1FF */
/* MultiCast Group Table */
#define AMCGT           0x200
#define AMCGTENTSIZE    4
#define AMCGTNUMENT     32
#define AMCGTENT(x)     (AMCGT + (x * AMCGTENTSIZE))
/* reserved             0x280-0x3FF */
/* semaphores */
#define ASEM            0x400
#define ASEMENTSIZE     (4*8)
#define ASEMNUMENT      8
#define ASEMCLR(x)      (ASEM + (x * ASEMENTSIZE) + 0x00)
#define ASEMSET(x)      (ASEM + (x * ASEMENTSIZE) + 0x04)
#define ASEMDEC(x)      (ASEM + (x * ASEMENTSIZE) + 0x08)
#define ASEMINC(x)      (ASEM + (x * ASEMENTSIZE) + 0x0C)
#define ASEMRES0(x)     (ASEM + (x * ASEMENTSIZE) + 0x10)
#define ASEMINC0(x)     (ASEM + (x * ASEMENTSIZE) + 0x14)
#define ASEMRES1(x)     (ASEM + (x * ASEMENTSIZE) + 0x18)
#define ASEMINCN0(x)    (ASEM + (x * ASEMENTSIZE) + 0x1C)
/* reserved             0x500-0xEFF */
/* Register Path Protection */
#define AREGPP          0xF00
#define AREGPPENTSIZE   4     

#define AREGPPNUMENT    4
#define AREGPPENT(x)    (AREGPP + (x * AREGPPENTSIZE))
/* reserved             0xF10-0xF1F */
/* Port State Table */
#define APST            0xF20
#define APSTENTSIZE     (4*2)
#define APSTNUMENT      2
#define APSTENTP2LM(x)  (APST + (x * APSTENTSIZE) + 0x00)
#define APSTENTPS(x)    (APST + (x * APSTENTSIZE) + 0x04)
/* reserved             0xF30-0xF7F */
/* Link State Table */
#define ALST            0xF80
#define ALSTENTSIZE     (4*16)
#define ALSTNUMENT      2
#define ALSTCNTLSTAT(x) (ALST + (x * ALSTENTSIZE) + 0x00)
#define ALSTADJFID(x)  (ALST + (x * ALSTENTSIZE) + 0x04)
#define ALSTERRCNT1(x)  (ALST + (x * ALSTENTSIZE) + 0x08)
#define ALSTFRMCNT(x)   (ALST + (x * ALSTENTSIZE) + 0x0C)
#define ALSTLINCNT(x)   (ALST + (x * ALSTENTSIZE) + 0x10)
#define ALSTEFRMCNT(x)  (ALST + (x * ALSTENTSIZE) + 0x14)
#define ALSTMHIAWCRDT(x)(ALST + (x * ALSTENTSIZE) + 0x18)
#define ALSTPHAWCRDT(x) (ALST + (x * ALSTENTSIZE) + 0x1C)
#define ALSTNTWCRDT03(x)(ALST + (x * ALSTENTSIZE) + 0x20)
#define ALSTNTWCRDT47(x)(ALST + (x * ALSTENTSIZE) + 0x24)
#define ALSTPHIRCRDT(x) (ALST + (x * ALSTENTSIZE) + 0x28)
#define ALSTNTRCRDT07(x)(ALST + (x * ALSTENTSIZE) + 0x2C)
#define ALSTDPSBCNT(x)  (ALST + (x * ALSTENTSIZE) + 0x30)
#define ALSTDLCRDT03(x) (ALST + (x * ALSTENTSIZE) + 0x34)
#define ALSTDLCRDT47(x) (ALST + (x * ALSTENTSIZE) + 0x38)
#define ALSTDLCRDT89(x) (ALST + (x * ALSTENTSIZE) + 0x3C)

#endif
/* Chip Event Table (Short aligned) */
#define ACET            0x1000
#define ACETENTSIZE     (2)
#define ACETNUMENT      32
#define ACETENT(x)      (ACET + (x * ACETENTSIZE))
/* Signal Event Table (Short aligned) */
#define ASET            0x1040
#define ASETENTSIZE     (2)
#define ASETNUMENT      14
#define ASETENT(x)      (ASET + (x * ASETENTSIZE))
/* reserved             0x105C-0x107F */
/* Event Path Table */
#define AEPT            0x1080
#define AEPTENTSIZE     (4)
#define AEPTNUMENT      4
#define AEPTENT(x)      (AEPT + (x * AEPTENTSIZE))
/* reserved             0x1090-0x109F */
/* Event Mask */
#define AEVMSKNUMMASK   2
/* Event Mask Write 1 to clear */
#define AEVMSKCLR0      0x10A0
#define AEVMSKCLR1      0x10A4
/* reserved             0x10A8-0x10BF */
/* Event Mask Write 1 to set */
#define AEVMSKSET0      0x10C0
#define AEVMSKSET1      0x10C4
/* reserved             0x10C8-0x10DF */
/* Raw Event Status */
#define AREVSTAT0       0x10E0 
#define AREVSTAT1       0x10E4
/* reserved             0x10E8-0x10FF */
/* Event Status */
#define AEVSTAT0        0x1100 
#define AEVSTAT1        0x1104
/* reserved             0x1108-0x111F */
/* Event Dispatch Control */
#define AEVDISPCNTRL    0x1120
/* reserved             0x1124-0x11EF */
/* Event Handler Control (we probably want to break these out) */
#define AEVHANCTRL      0x11F0
/* Path Invalidation Control */
#define APINVCTRL       0x11F4
/* Event Message Unit (EMU) definitions */
#define AEMUUPADR       0x11F8
#define AEMUSIZE        0x11FC
/* EMU controllers */
#define AEMU            0x1200
#define AEMUENTSIZE     (4*2)
#define AEMUNUMENT      9
#define AEMUINC(x)      (AEMU + (x * AEMUENTSIZE) + 0x0)
#define AEMUDEC(x)      (AEMU + (x * AEMUENTSIZE) + 0x4)
/* reserved             0x1248-0x127F */
/* EMU Offset Entries */
#define AEMUOFF         0x1280
#define AEMUOFFENTSIZE  (4)
#define AEMUOFFNUMENT   9
#define AEMUOFFSET(x)   (AEMUOFF + (x * AEMUOFFENTSIZE))
/* reserved             0x12A4-0x12BF */
/* EMU Lower Base Address Entries */
#define AEMULADR        0x12C0
#define AEMULOADRENTSIZE (4)
#define AEMULOADRNUMENT 9
#define AEMULOADR(x)    (AEMULADR + (x * AEMULOADRENTSIZE))
/* reserved             0x12E4-0x13FF */

/* Software Generated Frames */
#define ASGFFRAME       0x1600
#define ASGFNUMLINE     9
#define ASGFLINESIZE    4

/* reserved             0x1690-0x1697 */
/* SGF destination hi and lo addr, control, bytes rcv */
#define ASGFDESTLOADR   0x1698
#define ASGFDESTHIADR   0x169C
#define ASGFCNTRLSTAT   0x16A0
#define ASGFBYTESRCV    0x16A4
/* reserved             0x16A8-0x17FF */
/* P2P bridge configuration space */
#define ABRIDGECFG      0x1800
/* Gateway configuration space */
#define AGATECFG        0x1900
#define AGWPCICMD       (AGATECFG + 0x04)
#define ASGTCFGADDR     (AGATECFG + 0x40)
#define ASGTCFGDATA     (AGATECFG + 0x44)
#define ASGTIOADDR      (AGATECFG + 0x48)
#define ASGTIODATA      (AGATECFG + 0x4C)
#define ASECIDSELMASK   (AGATECFG + 0x70)
#define ADEVCON         (AGATECFG + 0x94)
#define		ADEVCON_COMBENA_MASK   (1 << 12)

#define ABAR2_SETUP     0x80
#define ABAR3_SETUP     0x84
#define ABAR4_SETUP     0x88
#define ABAR5_SETUP     0x8C
#define ADEVSTAT        0x98
#define         ADEVSTAT_ROOT_MASK      0x01
#define         ADEVSTAT_BRENA_MASK     0x04
#define		ADEVSTAT_CFENA_MASK     0x20

/* reserved             0x1A00-0x1BFF */
/* Source Channel Table */
#define ASCT            0x1C00
#define ASCTENTSIZE     (4*4)
#define ASCTNUMENT      8
#define ASCTLOADR(x)    (ASCT + (x * ASCTENTSIZE) + 0x0)
#define ASCTHIADR(x)    (ASCT + (x * ASCTENTSIZE) + 0x4)
#define ASCTLOCMPADR(x) (ASCT + (x * ASCTENTSIZE) + 0x8)
#define ASCTHICMPADR(x) (ASCT + (x * ASCTENTSIZE) + 0xC) 

/* Destination Channel Table */
#define ADCT            0x1D00
#define ADCTENTSIZE     (4*8)
#define ADCTNUMENT      8
#define ADCTLOADR(x)    (ADCT + (x * ADCTENTSIZE) + 0x0)
#define ADCTHIADR(x)    (ADCT + (x * ADCTENTSIZE) + 0x4)
#define ADCTLOCMPADR(x) (ADCT + (x * ADCTENTSIZE) + 0x8)
#define ADCTHICMPADR(x) (ADCT + (x * ADCTENTSIZE) + 0xC) 
#define ADCTPPROT0(x)   (ADCT + (x * ADCTENTSIZE) + 0x10) 
#define ADCTPPROT1(x)   (ADCT + (x * ADCTENTSIZE) + 0x14) 
/* reserved             (ADCT + (x * ADCTENTSIZE) + 0x18) */
/* reserved             (ADCT + (x * ADCTENTSIZE) + 0x1C) */

/* Path Table */
#define APT             0x1E00
#define APTENTSIZE      (4)
#define APTNUMENT       128
#define APTENT(x)       (APT + (x * APTENTSIZE))
/* Segment Table */
#define AST             0x2000
#define ASTENTSIZE      (4*2)
#define ASTNUMENT       1024
#define ASTENT(x)       (AST + (x * ASTENTSIZE))
/* Aruba specific SPC offset */
#define APT_INDEX               0
#define AST_INDEX               1
#define ASCT_INDEX              2

/* fixups */
#define SG_ARUBA_BAR_OFFSET     0x4000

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
#define ARUBA_RMAP_TABLE_INDEX_ST_0     0
#define ARUBA_RMAP_TABLE_INDEX_ST_1     1
#define ARUBA_RMAP_TABLE_INDEX_ST_2     2
#define ARUBA_RMAP_TABLE_INDEX_ST_3     3
#       define ARUBA_RMAP_TABLE_ST_INDEX_MAX ARUBA_RMAP_TABLE_INDEX_ST_3
#       define ARUBA_INVALID_ST_INDEX   (ARUBA_RMAP_TABLE_INDEX_ST_3+1)
#define ARUBA_RMAP_TABLE_INDEX_PT               4         
#define ARUBA_RMAP_TABLE_INDEX_SCT              5         

#define SG_NUM_RMAP_DEVDEP_MAX          6
#define ARUBA_BAR2_REDUNDANT            0x0100000 /* bit 20 */
#define ARUBA_BAR3_REDUNDANT            0x0200000 /* bit 21 */
#define ARUBA_BAR4_REDUNDANT            0x0400000 /* bit 22 */
#define ARUBA_BAR5_REDUNDANT            0x0800000 /* bit 23 */
#define SG_NUM_ELP_DEVDEP_MAX           5
#define ARUBA_BAR_MASK_32_BIT           0xFFF80000
#define ARUBA_BAR_MASK_64_BIT           SG_CONST_64(0x000FFFFFFFF80000)
#define ARUBA_BAR_MASK_SPAN             SG_CONST_64(0x1FFFFFFFF)
#define ABARSETUP_TYPE_32_BIT           0x0
#define ABARSETUP_TYPE_64_BIT           0x4
#define ABARSETUP_TYPE_MASK             0x6
#define ABARSETUP_PF                    0x8
#define SG_PATH_BAR2                    0
#define SG_PATH_BAR3                    1
#define SG_PATH_BAR4                    2
#define SG_PATH_BAR5                    3

#define EMU_SIZE_0K                     0
#define EMU_SIZE_4K                     1
#define EMU_SIZE_16K                    2
#define EMU_SIZE_64K                    3
#define EMU_MASK_LOW_4K                 0xFF8
#define EMU_MASK_LOW_16K                0x3FF8
#define EMU_MASK_LOW_64K                0xFFF8
#define EMU_MASK_MID_4K                 0xFFFFF000
#define EMU_MASK_MID_16K                0xFFFFC000
#define EMU_MASK_MID_64K                0xFFFF0000
/* broken into nibbles 3:0 = type (read/write), 7:4 = size */
#define SG_SGT_SIZE                     0x70  /* size in bits    6:4 */
#define SG_SGT_TYPE                     0x0C  /* read/write type 3:2 */
#define SG_SGT_PCI_CFG_TYPE             0x03  /* PCI type 0/1    1:0 */

#define SG_SGT_READ                     (0x01 << 2)
#define SG_SGT_WRITE                    (0x02 << 2)

#define SG_SGT_BYTE                     (0x01 << 4)
#define SG_SGT_WORD                     (0x02 << 4)
#define SG_SGT_DWORD                    (0x04 << 4)

#define SG_SGT_DWORD_READ               (SG_SGT_READ | SG_SGT_DWORD)
#define SG_SGT_WORD_READ                (SG_SGT_READ | SG_SGT_WORD)
#define SG_SGT_BYTE_READ                (SG_SGT_READ | SG_SGT_BYTE)
#define SG_SGT_DWORD_WRITE              (SG_SGT_WRITE | SG_SGT_DWORD)
#define SG_SGT_WORD_WRITE               (SG_SGT_WRITE | SG_SGT_WORD)
#define SG_SGT_BYTE_WRITE               (SG_SGT_WRITE | SG_SGT_BYTE)
#define SG_PCI_CONFIG_TYPE_0            0
#define SG_PCI_CONFIG_TYPE_1            1

#define NUM_PATH_BARS                   4
#define NUM_EMUS                        9
typedef struct {
     U32 address;
     U32 size;
     U32 low_mask;
     U32 mid_mask;
} sg_emu_t;

typedef struct {
     U32 base;
     sg_emu_t emu[9];
} sg_event_t;

typedef struct {
     U32 page_size;
     U16 page_shift;
     U16 msb_addr_mask;
     S32 num_entries;
     S8  valid;
     S8  redundant;
     S8  is64bit;
     S8  prefetchable;
     U64 bar_value;
     U64 phys_bar_value;
} bar_data_t;

/* Element of each array in shareable
 * resource (map)
 */
typedef struct _aruba_pte_cache_ {
     U16 pte;
} sg_aruba_pte_cache_t;
typedef struct _aruba_sce_cache_ {
     U32 trans_lower;
     U32 trans_upper;
     U32 compare_lower;
     U16 compare_upper;
     U16 ctl;
} sg_aruba_sce_cache_t;
typedef sg_aruba_sce_cache_t sce_rmap_cpy_t;

/*
 * Bit & mask definitions for Source Channel Control register
 */
#define SRC_CH_CTL_WA_ENA	(0x01 << 15)	/* bit 15   */
#define SRC_CH_CTL_PRE_ENA	(0x01 << 10)	/* bit 10   */
#define SRC_CH_CTL_PRA_MASK	(0x03FF)	/* bits 9:0 */

/* ARUBA devdep structure */
typedef struct _ARUBA_devdep {
     sg_rmap_t* rmap[SG_NUM_RMAP_DEVDEP_MAX];
     sg_aruba_pte_cache_t* pte_cache;
     sg_aruba_sce_cache_t* sce_cache;
     bar_data_t bar_info[NUM_PATH_BARS];
     sg_spc_elp_t elp[SG_NUM_ELP_DEVDEP_MAX];
     S32 sort_bar[NUM_PATH_BARS];
     sg_event_t event;
     U64  resp_frame_bus_addr;
     PS32 resp_frame_va;
} ARUBA_devdep_t;

/*
 * flag to be used in sg_pci_device_t struct
 * to indicate that passed-in (64-bit) BAR values
 * should be used instead of BAR values in regs.
 * -- can use to pass-in/down virtually-mapped BAR addrs.
 */
#define SG_ARUBA_USE_PASSED_IN_BAR_VALS 0x00000001

/*
 * struct passed from OS driver to ARUBA's driver_entry
 * -- allows more than just sg_pci_device_t to be passed
 *    to FPL layer, if need be.
 */
typedef struct _ARUBA_prim_info_ {
     U32              version;
     U32              flags;
     sg_pci_device_t* sg_pdev;
} ARUBA_prim_info_t;



/*
 */
#endif  /* __SGDEVA_H__ */
