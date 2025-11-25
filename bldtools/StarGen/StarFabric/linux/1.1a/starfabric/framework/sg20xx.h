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
 * @(#)$RCSfile: sg20xx.h,v $ $Revision: 1.16.2.1 $ (StarGen) $Date: 2002/10/31 20:56:47 $
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/major.h>

#include <linux/devfs_fs_kernel.h>

#include <linux/init.h> /* required for 2.4 style initization */
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/string.h>
#include <linux/interrupt.h> /* for tasklets */
#include <asm/io.h>
#include <asm/uaccess.h>
#include <linux/errno.h>
#include <linux/pci.h>	/* ioport.h included by pci.h */
#include <linux/irq.h>

#include "sgprims.h"
#include "sggraph.h"
#include "sgdeva.h"
#include "starfabric.h"
#include <linux/sf_ioctl.h>
#include "reg_access.h"

/* #define SG20XX_PATH_ROUTE_LEGACY 1 */


#define ROOT_FID_MASK 0xFFFFF800

#define SG20XX_ROUND_UP(Addr, Size) (((Addr)+(Size)-1u)&~((Size)-1))

#define SG20XX_PCI_VID		0x9902
#define SG20XX_PCI_DID		0x0002

#ifndef PCI_ANY_ID	/* needed for pre-2.4 */
#define PCI_ANY_ID (~0)
#endif

#define SG20XX_PCI_MAX_FCN  8
#define SG20XX_NUM_PCI_BARS 6

#define SG20XX_NUM_PCI_INSTANCE_MAX 64

#define SG20XX_PCI_MEM_BAR 2	/* use BAR[2] for upstream DMA */
#define SG20XX_PCI_MEM_BAR_BASE_REGION 0x00000000UL	/* Start @0		*/
#define SG20XX_PCI_MEM_BAR_SIZE_REGION 0x40000000UL	/* 1G			*/

#define SG20XX_PEER_BAR_BASE 3
#define SG20XX_PEER_BAR_MAX  5

#define SG20XX_PCI_MAX_DEV 16
#define SG_COS_SG20XX_DATA_DEFAULT SG_COS_ASYNCH

/* tags for variable that controls scan & config on gw-only leaf PCI busses */
#define SG20XX_DONT_SCAN_GW_LEAF_PCI_BUS 1
#define SG20XX_SCAN_GW_LEAF_PCI_BUS	 2
#define SG20XX_DONT_MAKE_MEM_CONN        4
/*
 * When local-fid == StarFabric root node, disable device config.
 *                                         (still does scan/discovery).
 * When local-fid == non-root node, enable device config.
 *                                  (receives chip events too!).
 */
#define SG20XX_DONT_CONFIGURE_SF_DEVICES 1
#define SG20XX_CONFIGURE_SF_DEVICES	 2

struct sg20xx_bar_setup {
     unsigned long per_ste_size;
     unsigned long base;   /* ==0 means put after end of previous BAR's region */
     unsigned int  type;   /* 32/64-bit; (non)prefetch */
};


/*
 * ordered defines indicating state of softc structure build-up.
 * The order here is the order that the buildup occurs in.  The 
 * order is reversed for teardown.
 *
 * This maybe overkill but is needed in some cases and done to 
 * make teardown stupidly simple.
 */
#define SG20XX_SOFTC_ALLOCATED		0x00000001
#define SG20XX_ENABLED_DEVICE		0x00000008
#define SG20XX_REG_REQ_REGION		0x00000100
#define SG20XX_IOREMAP_REG_REGION	0x00000200
#define SG20XX_INTR_REG_INTA		0x00000410 /* 2nd nibble = INTx mask */
#define SG20XX_INTR_SETUP		0x00000800
#define SG20XX_EMU_SETUP		0x00001000
#define SG20XX_FABRIC_SCANNED		0x00010000


typedef struct sg20xx_pci_softc {
     /* state to determine what level of teardown needs to be done. */
     unsigned int config_state;

     struct pci_dev		*pdev;		/* needed for teardown */
     struct pci_device_id	*pci_dev_id;	/* ditto               */
     sg_pci_device_t*		sg_pdev;
     starfabric_instance_t*	starfabric_instance;
     sg_dev_t*			sg_dev;
     int			minor_num;

     /* physical addresses of pci (2.4).  These need to be stored in 
      * order to free the io resources when breaking down the driver.
      */
     unsigned long gw_start[SG20XX_NUM_PCI_BARS]; /* one for each bar */
     unsigned long gw_len[SG20XX_NUM_PCI_BARS];
     unsigned long gw_flags[SG20XX_NUM_PCI_BARS];

     /* addresses used to access the device with read/b/w/l and writeb/w/l */
     void *vrt_reg[SG20XX_NUM_PCI_BARS];
     int spc_offset;
     int csr_offset;

     int count; /* enumerate sg20xx */

     /* interrupt-related support */
#define SG20XX_EMU0  0
#define SG20XX_EMU1  1
#define SG20XX_EMU2  2
#define SG20XX_EMU3  3
#define SG20XX_EMU4  4
#define SG20XX_EMU5  5
#define SG20XX_EMU6  6
#define SG20XX_EMU7  7
#define SG20XX_EMU8  8
#define SG20XX_INTA  SG20XX_EMU1
#define SG20XX_INTB  SG20XX_EMU2
#define SG20XX_INTC  SG20XX_EMU3
#define SG20XX_INTD  SG20XX_EMU4
#define SG20XX_PME   SG20XX_EMU5
#define SG20XX_ENUM  SG20XX_EMU6
#define SG20XX_SERR  SG20XX_EMU7
#define SG20XX_NOSIG SG20XX_EMU8

#define SG20XX_NUM_EMU_BUFS 9
/* #define AEMUENTSIZE     (4*2) */
     unsigned int        intr[SG20XX_NUM_EMU_BUFS];
     unsigned long intr_taken[SG20XX_NUM_EMU_BUFS];

     struct emu_buf_desc {
	  void* va;
	  void* head;  /* head of emu messages that OS starts parsing at */
	  void* tbuf;	/* tasklet buffer of chip events */
	  void* thead;	/* written to, inc'd by ISR */
	  void* ttail;  /* read from, inc'd by tasklet */
	  struct tasklet_struct tasklet;
	  struct sg20xx_pci_softc* softc;
	  U32 lower_pa;
	  U16 size_tag; /* 1K << (2*size_tag) */
	  U16 offset_neg;
     };
     U32                 emu_buf_upper_pa;
     struct emu_buf_desc emu_buf_desc[SG20XX_NUM_EMU_BUFS];
     U32                 doorbell_enable;
     struct tq_struct    leaf_wait_queue;
     U32                 wait_again;
} sg20xx_pci_softc_t;

#define SG20XX_EMU_SIZE_TAG_2_BYTE_SIZE(Size_Tag) \
				(1024 << ((Size_Tag) << 1))
#define SG20XX_NUM_SF_INSTANCE_MAX 64


#define SG20XX_PCI_BUS_NUM_INTERVAL 8
#define SG20XX_PCI_SUBBUS_MASK (SG20XX_PCI_BUS_NUM_INTERVAL-1)
#define SG20XX_PCI_BUS_PRIMARY(Pbus_num) \
		((Pbus_num & SG20XX_PCI_SUBBUS_MASK) ? 0 : 1)


#define SG20XX_SF_SOFTC_ALLOCATED	0x00000001
#define SG20XX_SF_CHIP_EVENT_SETUP	0x00000002

typedef
struct sg20xx_sf_softc {
     /* state to determine what level of teardown needs to be done. */
     unsigned int 		config_state;

     struct starfabric_dev		*sfdev;		/* needed for teardown */
     struct starfabric_device_id	*sf_dev_id;	/* ditto               */
     starfabric_instance_t*	starfabric_instance;
     int			minor_num;
     int			count; /* enumerate sg20xx_sf */
     struct pci_bus*		pbus;
     struct pci_dev*		gw_pdev;
} sg20xx_sf_softc_t;

typedef struct sg20xx_sf_sysdata {
     sg_dev_t*			sg_dev;
     starfabric_instance_t*	softc;
     int			leaf_bus_num;
     int			upstream_path_exists;
     sg_conn_node_t*		conn_node;
} sg20xx_sf_sysdata_t;

typedef struct resource pci_resource_t;

/* Note: resource[0]=IO; resource[1]=Memory in Linux PCI code */
#define PCI_IO_RES_INDEX  0
#define PCI_MEM_RES_INDEX 1

#define SG20XX_NUM_BAR_SETUP 4
#define SG20XX_GW_BAR2_OFFSET 0x18

#define SG_PEC_ASSERT 2
#define SG_PEC_DEASSERT 3
#define SG20XX_EPT_INDEX_CHIP 0
#define SG20XX_EPT_INDEX_SIGNAL 1

/*
 * Device-specific EVENT PECs
 */
#define SG20XX_PEC_DEV_SPEC_27 27
#define SG20XX_PEC_DEV_SPEC_28 28
#define SG20XX_PEC_DEV_SPEC_29 29

#define SG20XX_PEC_DOORBELL SG20XX_PEC_DEV_SPEC_28
#define SG20XX_SEC_DOORBELL 1

#define SG20XX_BAR0_REG_SIZE (32*1024)


typedef struct _sgt_cfg_access_ {
     U8 dev;
     U8 fcn;
     U8 offset;
     U8 size_type;
     U32 bus_num;
     union {
	  PS8 val8;
	  PS16 val16;
	  PS32 val32;
     } u;
     sg_dev_t* sg_dev;
} sgt_cfg_access_t;

/* TODO: put into sgdeva.h */
#define ADEVSTAT_BRIDGEDIS 0x04 /* bit 2 of chip status reg. */

/*
 * TODO: get added to Linux's pci.c EXPORT_SYMBOL list & in pci.h
 */
extern void pbus_assign_resources(struct pci_bus *bus, 
				  struct pbus_set_ranges_data *ranges);

#ifndef pci_for_each_bus
#define pci_for_each_bus(bus)				\
	for(bus  = pci_bus_b(pci_root_buses.next);	\
	    bus != pci_bus_b(&pci_root_buses);		\
	    bus  = pci_bus_b(bus->node.next) )
#endif


/*
 *
 */
