/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sg20xx.h,v $ $Revision: 1.20 $ (StarGen) $Date: 2004/07/08 22:01:28 $
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/major.h>
#include <linux/version.h>

//#include <linux/devfs_fs_kernel.h>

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

#include "../prims/sgprims.h"
#include "../prims/sggraph.h"
#include "../prims/sgdeva.h"
#include "starfabric.h"
/*#include <linux/sf_ioctl.h>*/
#include "reg_access.h"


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

typedef struct sg20xx_pci_softc {
 /* Calsoft : Task queues no longer exist in 2.6 kernel. Work queue is the most appropriate replacement for task queues. */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,20)
     struct delayed_work leaf_wqueue;
#elif LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0)
     struct work_struct	leaf_wqueue;
#else
     struct tq_struct    leaf_wait_queue;
#endif
     /* state to determine what level of teardown needs to be done. */
     unsigned int config_state;

     struct pci_dev		*pdev;		/* needed for teardown */
     struct pci_device_id	*pci_dev_id;	/* ditto               */
     sg_pci_device_t*		sg_pdev;
     starfabric_instance_t*	starfabric_instance;
     sg_dev_t*			sg_dev;
     int			minor_num;
     int                        is_root_node;
     int                        legacy_bridge_enabled;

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

     U32                 emu_buf_upper_pa;
     struct emu_buf_desc emu_buf_desc[SG20XX_NUM_EMU_BUFS];
     U32                 doorbell_enable;
     U32                 wait_again;
     U32		 wait_for_go_scan;
} sg20xx_pci_softc_t;

#define SG20XX_EMU_SIZE_TAG_2_BYTE_SIZE(Size_Tag) \
				(1024 << ((Size_Tag) << 1))
#define SG20XX_NUM_SF_INSTANCE_MAX 256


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


/*
 * sysdata struct in pci bus struct for path-routed pci
 */
typedef struct sg20xx_sf_sysdata {
     sg_dev_t*			sg_dev;
     starfabric_instance_t*	softc;
     int			leaf_bus_num;
     sg_path_spec_t*            upstream_path_spec;
     sg_conn_node_t*		conn_node;
} sg20xx_sf_sysdata_t;

/*
 * a bit more common for StarFabric code (_t typedef-ing)
 */
typedef struct pci_dev pci_dev_t;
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

/* fcn prototypes */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0)
extern int pci_setup_device(struct pci_dev *dev);
int sg20xx_sgt_cfg_read(struct pci_bus* bus, unsigned int devfn, int where, int size, u32 *val);
int sg20xx_sgt_cfg_write (struct pci_bus* bus, unsigned int devfn, int where, int size, u32 val);
#else
int sg20xx_sgt_cfg_read_d8(struct pci_dev *, int where, u8 *val);
int sg20xx_sgt_cfg_read_d16 (struct pci_dev *, int where, u16 *val);
int sg20xx_sgt_cfg_read_d32 (struct pci_dev *, int where, u32 *val);
int sg20xx_sgt_cfg_write_d8 (struct pci_dev *, int where, u8 val);
int sg20xx_sgt_cfg_write_d16(struct pci_dev *, int where, u16 val);
int sg20xx_sgt_cfg_write_d32 (struct pci_dev *, int where, u32 val);
#endif
extern int sg20xx_unmap_gw_bar0(struct sg20xx_sf_softc* softc);
extern int sg20xx_get_next_pci_bus_num(void);

#ifdef PATH_ROUTED_PCI_ONLY_SUPPORTED
extern int sg20xx_sf_leaf_gw_scan_mode;
extern int  sg20xx_map_gw_bar0(struct pci_bus* bus, struct sg20xx_sf_softc* softc);
#endif
extern int sg20xx_scan_path_routed_pci(struct starfabric_dev *sfdev,
                                       struct sg20xx_sf_softc* softc);
extern void sg20xx_sf_pci_free_resources(struct pci_dev *dev);

/* TODO: put into sgdeva.h */
#define ADEVSTAT_BRIDGEDIS 0x04 /* bit 2 of chip status reg. */

/*
 * TODO: get added to Linux's pci.c EXPORT_SYMBOL list & in pci.h
 */
/* Calsoft : pbus_assign_resources() deprecated in 2.6 kernel */
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,20)
extern void pci_bus_assign_resources(struct pci_bus *bus);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0)
extern void pbus_assign_resources(struct pci_bus *bus, 
				  struct pbus_set_ranges_data *ranges);
#endif
#endif

#ifndef pci_for_each_bus
#define pci_for_each_bus(bus)				\
	for(bus  = pci_bus_b(pci_root_buses.next);	\
	    bus != pci_bus_b(&pci_root_buses);		\
	    bus  = pci_bus_b(bus->node.next) )
#endif


/*
 * HISTORY
 *
 * $Log: sg20xx.h,v $
 * Revision 1.20  2004/07/08 22:01:28  dutile
 * merge to 1.2.3 release
 *
 * Revision 1.16.2.3.2.6  2004/04/16 20:11:13  dutile
 * update due to driver build changes
 *
 * Revision 1.16.2.3.2.5  2004/02/24 21:34:12  dutile
 * remove extra space in front of #undef
 *
 * Revision 1.16.2.3.2.4  2004/02/24 19:38:36  dutile
 * Mods to enable easier inclusion of path-routed, PCI leaf support
 *
 * Revision 1.19  2004/02/03 21:46:08  dutile
 * port from v1.2.2 release
 *
 * Revision 1.16.2.3.2.3  2004/01/08 18:57:03  dutile
 * cleanup before 1.2.2 release
 *
 * Revision 1.16.2.3.2.2  2003/11/21 20:07:17  dutile
 * add legacy_bridge_enabled flag in sg20xx_pci softc
 *
 * Revision 1.16.2.3.2.1  2003/11/14 21:07:23  dutile
 * add flag to softc to tag when bridge is root or leaf
 *
 * Revision 1.18  2003/08/01 20:44:27  dutile
 * merge v1.2-almost-v1.2.1
 *
 * Revision 1.16.2.3  2003/06/18 20:40:15  dutile
 * Increase MAX sg20xx_sf to 256
 *
 * Revision 1.16.2.2  2003/03/31 21:47:19  dutile
 * add wait_for_go_scan in pci_softc
 *
 * Revision 1.17  2002/11/01 18:21:09  dutile
 * Merge to sdk-1-1-linux-patches
 *
 * Revision 1.16.2.1  2002/10/31 20:56:47  dutile
 * Add ifndef for pci_for_each_bus macro, since latter Linux release
 * *finally* added it.
 *
 * Revision 1.16  2002/08/23 14:56:58  dutile
 * Cleanup debug printk/DRVR_DBG statements
 *
 * Revision 1.15  2002/08/13 23:00:35  dutile
 * Moved SG20XX_PCI_DEV_BAR_[BASE_,SIZE_]REGION to sgarch.h
 *
 * Revision 1.14  2002/08/07 22:05:33  dutile
 * Added task queue when a leaf/non-root node is waiting for fabric init-enum.
 *
 * Revision 1.13  2002/05/23 18:05:41  dutile
 * Added element to emu_buf struct for tasklet-based event handling
 *
 * Revision 1.12  2002/04/01 22:18:34  dutile
 * Added defines for tunable test/debug tricks; doorbell support
 *
 * Revision 1.11  2002/02/25 23:32:03  dutile
 * Changed CoS defaults for path-routed data from HP-ASYNCH to ASYNCH.
 *
 * Revision 1.10  2002/01/25 01:05:20  dutile
 * Fix BAR0_REG_SIZE and add couple defines for dev-specific event PEC codes
 *
 * Revision 1.9  2002/01/16 23:16:43  dutile
 * (1) remove use of pci_bus_g; use existing pci_bus_b() macro in pci.h
 * (2) rename elements in structs for better clarity in code.
 *
 * Revision 1.8  2001/12/06 22:37:39  dutile
 * Add pdev, pbus ptrs to sg20xx_sf_softc to enable mem-cleanup
 *
 * Revision 1.7  2001/11/30 19:32:27  dutile
 * prefix ROUND_UP to avoid name conflict
 *
 * Revision 1.6  2001/11/28 15:50:03  dutile
 * Fix double definition of SG20XX_EMU8
 *
 * Revision 1.5  2001/11/20 21:24:36  dutile
 * Added new defines to skip PCI scanning on leaf-gw by default.
 * Renamed array indices related to INTx & EMUy to be EMUy-based.
 * Added event-setup bit def. in softc.
 *
 * Revision 1.4  2001/10/12 21:01:14  dutile
 * changes, additions for event handling
 *
 * Revision 1.3  2001/08/21 23:12:06  dutile
 * Remove all code related to socket-level reg. access simulation
 *
 * Revision 1.2  2001/08/04 00:49:27  dutile
 * added config-flag to help in teardown
 *
 * Revision 1.1  2001/08/01 21:40:48  dutile
 * First version after split from osdeva
 *
 *
 * $EndLog$
 *
 */
