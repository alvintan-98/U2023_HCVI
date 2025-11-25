/*
    Linux driver for Tundra universeII PCI to VME bridge, kernel 2.4.x
    Copyright (C) 2002 Andreas Ehmanns <ehmanns@iskp.uni-bonn.de>
 
    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#ifndef _UNIVERSEII_
#define _UNIVERSEII_

struct list_packet_type {
  unsigned int dctl;
  unsigned int dtbc;
  unsigned int dva;
  int list;
};


struct irq_setup_type {
  int vmeIrq;
  int vmeStatus;
  int vmeAddrSt;
  int vmeValSt;
  int vmeAddrCl;
  int vmeValCl;
};


#define IRQ_VOWN    0x0001
#define IRQ_VIRQ1   0x0002
#define IRQ_VIRQ2   0x0004
#define IRQ_VIRQ3   0x0008
#define IRQ_VIRQ4   0x0010
#define IRQ_VIRQ5   0x0020
#define IRQ_VIRQ6   0x0040
#define IRQ_VIRQ7   0x0080
#define IRQ_DMA     0x0100
#define IRQ_LERR    0x0200
#define IRQ_VERR    0x0400
#define IRQ_res     0x0800
#define IRQ_IACK    0x1000
#define IRQ_SWINT   0x2000
#define IRQ_SYSFAIL 0x4000
#define IRQ_ACFAIL  0x8000

// See Page 2-77 in the Universe User Manual
typedef struct {
  unsigned int dctl;   // DMA Control
  unsigned int dtbc;   // Transfer Byte Count
  unsigned int dlv;    // PCI Address
  unsigned int res1;   // Reserved
  unsigned int dva;    // Vme Address
  unsigned int res2;   // Reserved
  unsigned int dcpp;   // Pointer to Numed Cmd Packet with rPN
  unsigned int res3;   // Reserved
} TDMA_Cmd_Packet;

//-----------------------------------------------------------------------------
// Below here is normaly not used by a user module
//-----------------------------------------------------------------------------
// Define for the Universe

#define CONFIG_REG_SPACE 0xA0000000

#define PCI_SIZE_8	0x0001
#define PCI_SIZE_16	0x0002
#define PCI_SIZE_32	0x0003

#define PCI_ID          0x0000
#define PCI_CSR        	0x0004
#define PCI_CLASS	0x0008
#define PCI_MISC0  	0x000C
#define PCI_BS		0x0010
#define PCI_MISC1       0x003C

// Master images 0 .. 7

#define LSI0_CTL	0x0100
#define LSI0_BS		0x0104
#define LSI0_BD         0x0108
#define LSI0_TO		0x010C

#define LSI1_CTL	0x0114
#define LSI1_BS		0x0118
#define LSI1_BD		0x011C
#define LSI1_TO		0x0120

#define LSI2_CTL	0x0128
#define LSI2_BS		0x012C
#define LSI2_BD		0x0130
#define LSI2_TO		0x0134

#define LSI3_CTL	0x013C
#define LSI3_BS		0x0140
#define LSI3_BD		0x0144
#define LSI3_TO		0x0148

#define LSI4_CTL	0x01A0
#define LSI4_BS		0x01A4
#define LSI4_BD		0x01A8
#define LSI4_TO		0x01AC

#define LSI5_CTL	0x01B4
#define LSI5_BS		0x01B8
#define LSI5_BD		0x01BC
#define LSI5_TO		0x01C0

#define LSI6_CTL	0x01C8
#define LSI6_BS		0x01CC
#define LSI6_BD		0x01D0
#define LSI6_TO		0x01D4

#define LSI7_CTL	0x01DC
#define LSI7_BS		0x01E0
#define LSI7_BD		0x01E4
#define LSI7_TO		0x01E8


// Slave images 0 .. 7

#define VSI0_CTL        0x0F00
#define VSI0_BS         0x0F04
#define VSI0_BD         0x0F08
#define VSI0_TO         0x0F0C

#define VSI1_CTL        0x0F14
#define VSI1_BS         0x0F18
#define VSI1_BD         0x0F1C
#define VSI1_TO         0x0F20

#define VSI2_CTL        0x0F28
#define VSI2_BS         0x0F2C
#define VSI2_BD         0x0F30
#define VSI2_TO         0x0F34

#define VSI3_CTL        0x0F3C
#define VSI3_BS         0x0F40
#define VSI3_BD         0x0F44
#define VSI3_TO         0x0F48

#define VSI4_CTL        0x0F90
#define VSI4_BS         0x0F94
#define VSI4_BD         0x0F98
#define VSI4_TO         0x0F9C

#define VSI5_CTL        0x0FA4
#define VSI5_BS         0x0FA8
#define VSI5_BD         0x0FAC
#define VSI5_TO         0x0FB0

#define VSI6_CTL        0x0FB8
#define VSI6_BS         0x0FBC
#define VSI6_BD         0x0FC0
#define VSI6_TO         0x0FC4

#define VSI7_CTL        0x0FCC
#define VSI7_BS         0x0FD0
#define VSI7_BD         0x0FD4
#define VSI7_TO         0x0FD8


#define SCYC_CTL	0x0170
#define SCYC_ADDR    	0x0174
#define SCYC_EN		0x0178
#define SCYC_CMP	0x017C
#define SCYC_SWP	0x0180
#define LMISC		0x0184
#define SLSI		0x0188
#define L_CMDERR	0x018C
#define LAERR		0x0190

#define DCTL		0x0200
#define DTBC		0x0204
#define DLA		0x0208
#define DVA		0x0210
#define DCPP		0x0218
#define DGCS		0x0220
#define D_LLUE		0x0224

#define LINT_EN		0x0300
#define LINT_STAT	0x0304
#define LINT_MAP0	0x0308
#define LINT_MAP1	0x030C
#define LINT_MAP2	0x0340
#define VINT_EN		0x0310
#define VINT_STAT	0x0314
#define VINT_MAP0	0x0318
#define VINT_MAP1	0x031C
#define STATID		0x0320
#define V1_STATID	0x0324
#define V2_STATID	0x0328
#define V3_STATID	0x032C
#define V4_STATID	0x0330
#define V5_STATID	0x0334
#define V6_STATID	0x0338
#define V7_STATID	0x033C

#define MAILBOX0        0x0348
#define MAILBOX1        0x034C
#define MAILBOX2        0x0350
#define MAILBOX3        0x0354

#define MAST_CTL	0x0400
#define MISC_CTL	0x0404
#define MISC_STAT	0x0408
#define USER_AM		0x040C

#define VRAI_CTL	0x0F70
#define VRAI_BS		0x0F74
#define VCSR_CTL	0x0F80
#define VCSR_TO		0x0F84
#define V_AMERR		0x0F88
#define VAERR		0x0F8C

#define VCSR_CLR	0x0FF4
#define VCSR_SET	0x0FF8
#define VCSR_BS		0x0FFC


// Address defines for the eight master images

const unsigned long pci_base_addr[] = {
  0xC1000000,
  0xC2000000,
  0xC3000000,
  0xC4000000,
  0xC5000000,
  0xC6000000,
  0xC7000000
};

#endif
