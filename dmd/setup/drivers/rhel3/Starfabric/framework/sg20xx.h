/*
 * Copyright 1999-2004 StarGen, Inc. All rights reserved.
 * 
 * This  source code ("Original  Source Code")  is furnished  by StarGen,
 * Inc.  ("StarGen") under this license agreement ("License"), and may be
 * used and  copied only  in accordance with  the terms of  this License.
 * Any  use or  copying  of  the Original  Source  Code constitutes  your
 * agreement to be bound by the terms of this License.
 * 
 * License Grant.  Subject  to the terms of this  License, StarGen hereby
 * grants  to you  a non-exclusive,  non-transferable, non-sublicensable,
 * royalty-free license:
 * 
 * (i)  to internally  reproduce, display,  modify and  create derivative
 * works from the Original Source  Code ("Derivative Works") for the sole
 * purpose of creating your products (Original Source Code and Derivative
 * Works hereinafter referred to collectively as "Source Code");
 * 
 * (ii) to  internally create, reproduce and distribute  object code from
 * the Source Code ("Object Code")  for the sole purpose of creating your
 * products;
 * 
 * (iii) to externally distribute copies of the Object Code solely to end
 * users of  your products  ("End Users") and  only in bundled  form with
 * your products; and
 * 
 * (iv) to modify the documentation and other materials or items provided
 * with the  Original Source Code ("Documentation") and  to reproduce and
 * distribute internally such modified documentation in any form;
 * 
 * provided that  all such End Users agree  to be bound by  a written end
 * user  software  licensing agreement  containing  terms and  conditions
 * consistent with  this License and  no less restrictive than  those set
 * forth in your  standard End User software licensing  agreement.  In no
 * event  may  you  distribute  externally  any of  the  Source  Code  or
 * Documentation.   You are  permitted  to make  a  reasonable number  of
 * copies of  the Source Code  and Object Code  (collectively "Software")
 * and Documentation, provided that all such copies are for your internal
 * use and provided  further that you include all  of StarGen's copyright
 * and other proprietary notices on  each copy.  You may use the Software
 * solely on  systems with  StarFabric attached consisting  of components
 * designed  and manufactured  for StarFabric  topologies.   This license
 * grant is limited  to StarGen's intellectual property rights  in and to
 * the  Software  and  Documentation  and  does  not  include  any  other
 * copyright, patent or intellectual  property rights.  All copies of the
 * Software and  Documentation are subject  to this License.   All rights
 * not expressly granted herein are reserved.
 * 
 * Proprietary Rights. The Software and Documentation are the property of
 * StarGen or its licensors and are protected by copyright, patent and/or
 * other applicable laws.  No title or ownership in or to the Software or
 * Documentation is transferred to you.  All intellectual property rights
 * associated with  the Derivative  Works and any  modified documentation
 * created by you (but not the products developed by you using the Source
 * Code) shall be owned by StarGen; provided, however, that StarGen shall
 * have no  rights independently to distribute any  such Derivative Works
 * externally  to any  third parties.   Your right  to use  and  copy the
 * Derivative  Works is subject  to the  terms of  the license  grant set
 * forth in  this License.  To  the extent you  may acquire any  right or
 * interest in the Derivative Works  by operation of law, you irrevocably
 * assign all such right and  interest exclusively to StarGen.  You agree
 * to  maintain all  portions of  the  Source Code,  and the  algorithms,
 * technology and know-how embodied therein and all documentation and any
 * other materials  or items related  thereto ("Proprietary Information")
 * in  confidence as  you  would your  own  confidential and  proprietary
 * material.  You shall not cause or permit disclosure of any Proprietary
 * Information to  any person other  than your employees  and consultants
 * whose  responsibilities require  access to  such material  without the
 * prior  written  consent  of  StarGen.   You  may  not  use  the  name,
 * trademark, trade name  or logo of StarGen in  advertising or publicity
 * pertaining to distribution of  the Software without the specific prior
 * written permission of StarGen.  You must prominently mark, as not part
 * of the original and not provided by StarGen, all modifications made to
 * the Software.
 * 
 * Restrictions. You shall not:
 * 
 * 1) Copy  the  Software or  Documentation  in  any  manner or  for  any
 * purpose, except as permitted in this License;
 * 
 * 2) Resell  or  distribute the  Software,  or  any  copy, by  transfer,
 * lease,loan or any other means, or  make it available for use by others
 * in  any time-sharing,  service  bureau or  other similar  arrangement,
 * except as permitted in this License; or
 * 
 * 3) Disclose  or use  and  Proprietary Information  of  StarGen in  any
 * manner other than as expressly authorized in this License.
 * 
 * Term and Termination. This License is effective until terminated. Your
 * rights under this License  will terminate automatically without notice
 * from  StarGen if you  fail to  comply with  any of  the terms  of this
 * License, and  upon termination of  this License, you will  destroy all
 * copies of the  Software and Documentation in your  possession or under
 * your control.
 * 
 * Disclaimer of  Warranties. THE  SOFTWARE IS LICENSED  TO YOU  "AS IS",
 * WITH NO  GUARANTY OR WARRANTY  OF ANY KIND.  STARGEN  HEREBY DISCLAIMS
 * ALL   REPRESENTATIONS  AND   WARRANTIES   WHATSOEVER,  WHETHER   ORAL,
 * EXPRESSED,  IMPLIED,  STATUTORY  OR  OTHERWISE, WITH  RESPECT  TO  THE
 * SOFTWARE, DOCUMENTATION  AND ANY OTHER MATERIALS OR  ITEMS PROVIDED IN
 * CONNECTION  WITH  THIS  LICENSE,  INCLUDING, WITHOUT  LIMITATION,  ALL
 * IMPLIED  WARRANTIES  OF  MERCHANTABILITY,  FITNESS  FOR  A  PARTICULAR
 * PURPOSE, TITLE, AND  NON-INFRINGEMENT OF INTELLECTUAL PROPERTY RIGHTS,
 * OR  ARISING FROM  COURSE OF  DEALING, COURSE  OF USAGE,  OR  COURSE OF
 * PERFORMANCE.  YOUR USE OF  AND RELIANCE ON THE SOFTWARE, DOCUMENTATION
 * AND ANY OTHER SUCH MATERIALS OR ITEMS IS SOLELY AT YOUR OWN RISK.  THE
 * SOFTWARE, DOCUMENTATION AND ANY OTHER  SUCH MATERIALS OR ITEMS ARE NOT
 * ERROR FREE.  THE ENTIRE RISK AS  TO THE QUALITY AND PERFORMANCE OF THE
 * SOFTWARE  IS   WITH  YOU.   THE   INFORMATION  IN  THE   SOFTWARE  AND
 * DOCUMENTATION IS  SUBJECT TO CHANGE WITHOUT NOTICE  AND CONSTITUTES NO
 * COMMITMENT BY STARGEN TO PROVIDE ANY SUPPORT OR DEVELOPMENT, EXCEPT AS
 * OTHERWISE EXPLICITLY SET FORTH IN  A SUPPORT AGREEMENT BETWEEN YOU AND
 * STARGEN WITH RESPECT TO THE SOFTWARE.  EXCEPT AS OTHERWISE PROVIDED IN
 * ANY SUCH  SUPPORT AGREEMENT, SHOULD THE SOFTWARE  PROVE DEFECTIVE, YOU
 * ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.
 * 
 * Limitation of  Liability. IN  NO EVENT SHALL  STARGEN OR  ITS PARENTS,
 * SUBSIDIARIES, AFFILIATES, SHAREHOLDERS, DIRECTORS, OFFICERS, EMPLOYEES
 * OR AGENTS  (COLLECTIVELY, "LICENSOR")  BE LIABLE TO  YOU OR  ANY THIRD
 * PARTY  FOR ANY  DAMAGES OF  ANY NATURE  WHATSOEVER  INCLUDING, WITHOUT
 * LIMITATION,    ANY    INDIRECT,    SPECIAL,   INCIDENTAL,    PUNITIVE,
 * CONSEQUENTIAL,  EXEMPLARY  OR  SIMILAR  DAMAGES,  INCLUDING,  BUT  NOT
 * LIMITED  TO, DAMGAGES FOR  LOSS OF  PROFITS, REVENUES,  SAVINGS, DATA,
 * COVER,  LOSS OF  OR  INTERRUPTION OF  BUSINESS  ARISING OUT  OF OR  IN
 * CONNECTION  WITH THIS  LICENSE  OR THE  USE  OR INABILITY  TO USE  THE
 * SOFTWARE, DOCUMENTATION  OR ANY OTHER  MATERIALS OR ITEMS  PROVIDED IN
 * CONNECTION  WITH THIS  LICENSE.   THIS LIMITATION  OF LIABILITY  SHALL
 * APPLY EVEN  IF: (I)  LICENSOR WAS ADVISED  OF THE POSSIBILITY  OF SUCH
 * DAMAGES AND/OR SUCH DAMAGES WERE  FORESEEABLE; (II) THERE IS A FAILURE
 * OF ESSENTIAL PURPOSE OF A LIMITED REMEDY; OR (III) LICENSOR ENGAGED IN
 * NEGLIGENCE  OR GROSS  NEGLIGENCE, AND  IRRESPECTIVE OF  THE  THEORY OF
 * LIABILITY.   IN NO  EVENT SHALL  THE AGGREGATE  LIABILITY  OF LICENSOR
 * EXCEED THE AMOUNT PAID TO STARGEN FOR THE SOFTWARE.
 * 
 * Indemnification. You will indemnify, defend and hold Licensor harmless
 * from and against  any and all losses resulting from  or arising out of
 * any  action brought  by any  third party  against  Licensor, including
 * costs  and reasonable  attorneys' fees,  in connection  with  the use,
 * modification or  distribution of the Software or  any derivative works
 * thereof or any breach of the terms of this License.
 * 
 * Trademarks.   STARGEN  and  STARFABRIC  are registered  trademarks  of
 * StarGen, Inc.
 * 
 * General.  This License is governed  by the laws of the Commonwealth of
 * Massachusetts  and  the  United   States.   You  understand  that  the
 * Software, the  information contained therein and  in the Documentation
 * may be subject  to restrictions on export, including,  but not limited
 * to, under the Export Administration  Regulations of the U.S. Bureau of
 * Export  Administration, in  addition to  restrictions imposed  by this
 * License.   You agree  to  comply  with all  such  restrictions at  all
 * times. If any provision of  this agreement is determined to be invalid
 * under any applicable  statute or rule of law, it is  to that extent to
 * be  deemed omitted,  and the  balance  of the  agreement shall  remain
 * enforceable.
 * 
 * This License constitutes the entire agreement between the parties with
 * respect to  the Software licensed hereunder and  the Documentation and
 * supersedes all prior  or contemporaneous understandings regarding such
 * subject  matter.  Any  amendments must  be  in writing  and signed  by
 * StarGen.
 * 
 *
 */
/*
 * @(#)$RCSfile: sg20xx.h,v $ $Revision: 1.16.2.3.2.3 $ (StarGen) $Date: 2004/01/08 18:57:03 $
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
 * Change the following line from #undef to #define
 * or #define to #undef to determine inclusion of
 * PATH-ROUTED PCI support in this module.
 */
#undef PATH_ROUTED_PCI_ONLY_SUPPORTED

/* #define SG20XX_PATH_ROUTE_LEGACY 1 */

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
int sg20xx_sgt_cfg_read_d8(struct pci_dev *, int where, u8 *val);
int sg20xx_sgt_cfg_read_d16 (struct pci_dev *, int where, u16 *val);
int sg20xx_sgt_cfg_read_d32 (struct pci_dev *, int where, u32 *val);
int sg20xx_sgt_cfg_write_d8 (struct pci_dev *, int where, u8 val);
int sg20xx_sgt_cfg_write_d16(struct pci_dev *, int where, u16 val);
int sg20xx_sgt_cfg_write_d32 (struct pci_dev *, int where, u32 val);
extern int sg20xx_unmap_gw_bar0(struct sg20xx_sf_softc* softc);
extern int sg20xx_get_next_pci_bus_num(void);

#ifdef PATH_ROUTED_PCI_ONLY_SUPPORTED
extern int sg20xx_sf_leaf_gw_scan_mode;
extern int sg20xx_scan_path_routed_pci(struct starfabric_dev *sfdev,
                                       struct sg20xx_sf_softc* softc);
extern void sg20xx_sf_pci_free_resources(struct pci_dev *dev);
extern int  sg20xx_map_gw_bar0(struct pci_bus* bus, struct sg20xx_sf_softc* softc);
#endif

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
