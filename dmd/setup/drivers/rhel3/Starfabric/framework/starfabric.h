#ifndef __STARFABRIC_LINUX_H__
#define __STARFABRIC_LINUX_H__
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
 * @(#)$RCSfile: starfabric.h,v $ $Revision: 1.22.2.13.2.6 $ (STARGEN) $Date: 2004/01/08 18:57:26 $
 */
#include <linux/ioport.h>
#include <linux/list.h>
#include "sgarch.h"


/* StarGen edge device -- Star-PCI bridge -- SG2010 */
#ifndef PCI_VENDOR_ID_STARGEN
#define PCI_VENDOR_ID_STARGEN	 0x9902
#define PCI_DEVICE_ID_SG20XX_PPB 0x0001
#define PCI_DEVICE_ID_SG20XX_GW	 0x0002
#endif


/*
 * StarFabric Vendor & Device IDs
 *
 * TODO: make a separate starfabric_ids.h file for the following
 */
#define STARFABRIC_ANY_ID (~0)	/* thus, 0xFFF...FFF is reserved everywhere */


#define STARFABRIC_VENDOR_ID_STARGEN	0x0001
#define STARFABRIC_DEVICE_ID_SG20XX_GW	0x0001
#define STARFABRIC_DEVICE_ID_BAHAMA	0x0002

#define STARFABRIC_LOCAL_FID_PARENT_BUS_PCI	0x0001


/*
 * comment this out if OS provides a bcopy
 */
#define bzero(Buf,Size) memset((Buf), 0, (size_t)(Size))

/*
 * macro to do user/kernel buffer (address) check
 * and perform appropriate copy_to_user/copy_from_user (if user buffer)
 * or memcpy (if kernel buffer).
 */
#include <asm/page.h> /* for PAGE_OFFSET */
#define SF_BUF_COPY_TO(To, From, Size)		\
     if ((unsigned long)To & PAGE_OFFSET)	\
	  memcpy(To, From, (Size));		\
     else					\
	  if (copy_to_user(To, From, (Size)))	\
	     /* if >0, not all was copied */	\
	     return -EFAULT;

#define SF_BUF_COPY_FROM(To, From, Size) 	\
     if ((unsigned long)From & PAGE_OFFSET)	\
	  memcpy(To, From, (Size));		\
     else					\
	  if (copy_from_user(To, From, (Size)))	\
	     /* if >0, not all was copied */	\
	     return -EFAULT;

/*
 * Put instance id/tag/number in bits 52->55
 * Note: access-type -- mem,io,cfg -- in bits 56->59
 */
#define SF_INSTANCE_ID_SHIFT 52
#define SF_INSTANCE_ID_MASK  0x03

/*
 * for /proc support... someday...
 */
#define STARFABRIC_DEVICE_ID_VERSION	1	/* Version 1 table */

struct starfabric_device_id {
     unsigned int dev_id_version;	/* So kernel can id its rev. for modutils to id */
     unsigned int vendor, device;	/* Vendor and device ID or STARFABRIC_ANY_ID */
     unsigned int oem_vendor_driver;	/* OEM Vendor Driver ID 's or STARFABRIC_ANY_ID */
     unsigned int starprotocol_rev;	/* in case driver re-compiled for diff. protocol */
     unsigned int sf_class, class_mask;	/* (class,subclass,prog-if) triplet */
     unsigned long driver_data;		/* Data private to the driver */
};


#ifdef __KERNEL__

#define STARFABRIC_DEV_CNT_COMPATIBLE	4
#define STARFABRIC_DEV_CNT_IRQ		2
#define STARFABRIC_DEV_CNT_DMA		2
#define STARFABRIC_DEV_CNT_RESOURCE	12

#define starfabric_dev_g(n) list_entry(n, struct starfabric_dev, global_list)
#define starfabric_dev_b(n) list_entry(n, struct starfabric_dev, bus_list)
#define starfabric_drv_g(n) list_entry(n, struct starfabric_driver, node)

#define starfabric_for_each_dev(dev) 				\
	for ( dev  = starfabric_dev_g(starfabric_devices.next);	\
	      dev != starfabric_dev_g(&starfabric_devices);	\
	      dev  = starfabric_dev_g(dev->global_list.next))

#define starfabric_for_each_dev_reverse(dev)			\
	for(dev  = starfabric_dev_g(starfabric_devices.prev);	\
	    dev != starfabric_dev_g(&starfabric_devices);	\
	    dev  = starfabric_dev_g(dev->global_list.prev))

#define starfabric_for_each_drvr(drv)				\
	for ( drv  = starfabric_drv_g(starfabric_drivers.next);	\
	      drv != starfabric_drv_g(&starfabric_drivers);	\
	      drv  = starfabric_drv_g(drv->node.next))

#define starfabric_for_each_bus_dev(bus, dev)			\
	for ( dev  = starfabric_dev_g(bus->devices.next);	\
	      dev != NULL;					\
	      dev  = starfabric_dev_g(dev->bus_list.next))

#define SF_INVALID_PEC 0xFFFFFFFF
#define SF_INVALID_SEC 0xFFFFFFFF
#define SF_INVALID_EVENT_PATH 0xFFFFFFFF
#define SF_DEFAULT_CHIP_EVENT_COS SG_COS_PROVISIONING
#define SF_EVENT_SRC_HASH_SIZE SG_GRAPH_HASH_TABLE_SIZE
#define SF_EVENT_DEFAULT_TURN_PATH SF_INVALID_EVENT_PATH
#define SF_EVENT_FLAGS_ENABLE_EVENT	0x0001
#define SF_EVENT_FLAGS_DISABLE_EVENT	0x0002
#define SF_EVENT_FLAGS_SETUP_TABLES	0x0100
#define SF_EVENT_FLAGS_DISABLE_TABLES	0x0200
#define SF_MAX_WR_MSG_PROTOCOL_ID	7
#define SF_WR_MSG_PROTOCOL_ID_MASK	0x0007

#define SG_EVENT_PATH_MASK (SG_EXIT_PORT_MASK | SG_TC_MASK | SG_TURNS_MASK)
#define SG_EVENT_PATH_SHIFT 8

#define SF_WR_MSG_FLAG_SAME_DWORD	0x0010
#define SF_WR_MSG_FLAG_MASK_DWORD	0x0020
#define SF_WR_MSG_FLAG_ANY_DWORD	0x0040

#define SF_CALLBACK_FLAG_KERNEL	0x1
#define SF_CALLBACK_FLAG_USER	0x2

typedef void (*sf_callback_routine_t)(U32 msg_dw0, U32 msg_dw1, 
				      sg_dev_t* sg_dev, void* param);
typedef void (*sf_mcast_wrack_callback_routine_t)(U32 msg_dw0, U32 msg_dw1, 
						  U32 mcast_id, void* param);

typedef U16 starfabric_sec_list_t; /* a list of sec's is a list of U16's */

/* Can have multiple callbacks registered per event (per PEC value) */
/* - kernel-level callback struct */
typedef struct _event_callback_t {
     struct list_head		list;
     sf_callback_routine_t	callback;
     void*			param;
     U16			flags;
     U16			rsvd;
} sf_event_callback_t;

typedef struct _sf_event_sec_list {
     struct list_head		list;
     struct list_head		callback_list;
     U16			flags;      /* architected sec format; full dword as sec */
     U16			num_sec;
     starfabric_sec_list_t*	sec_list;   /* ptr to array of size num_sec */
} sf_event_sec_list_t;

typedef struct _sf_wr_msg_event_list {
     struct list_head		list;
     struct list_head		callback_list;
     U32			msg_mask;
     U32			msg_match;
} sf_wr_msg_event_list_t;

/* Helpful macros to register SEC list with given PEC */
#define SF_SEC_LIST_SIZE(Spec_list) (sizeof(Spec_list)/(sizeof(starfabric_sec_list_t)))
/*
 * next macro generates the last 4 fields of pec_sec_callback struct
 *
 */
#define SF_SEC_LIST_SPEC(Spec_list) \
   0L,SF_EVENT_DEFAULT_TURN_PATH,SF_CALLBACK_FLAG_KERNEL,\
   SF_SEC_LIST_SIZE(Spec_list),Spec_list

typedef struct _starfabric_pec_sec_callback {
     U32			pec;
     void*			callback;
     void*			param;
     sg_turn_path_t		turn_path;
     U16			flags;		/* user- or kernel-level callback */
     U16        		num_sec;
     starfabric_sec_list_t*	sec_list; /* ptr to num_sec array to enable with this pec */
} starfabric_pec_sec_callback_t;

typedef struct _starfabric_wr_msg_callback {
     U32		pec;
     U16		protocol_id;
     U16		flags;
     void*		callback;
     void*		param;
     sg_turn_path_t	turn_path;
     U32		msg_mask;
     U32		msg_match;
} starfabric_wr_msg_callback_t;

typedef struct _starfabric_mcast_wrack_callback {
     struct list_head		list;	/* list to sf_event_callback_t list */
} sf_mcast_wrack_callback_t;

/*
 * Hash Table to map Event Message Path to FID, associated callbacks
 */
typedef struct _starfabric_event_src_hash_ {
     struct list_head		list;
     sg_turn_path_t		path;	/* could have multiple paths to same sf_dev */
     struct starfabric_dev*	sf_dev;
} sf_event_hash_t;


/*
 * The starfabric_dev structure is used to describe STARFABRIC devices.
 */
struct starfabric_dev {
     struct list_head global_list; /* node in list of all STARFABRIC devices */
     struct list_head bus_list;		/* node in per-bus list */
     struct starfabric_bus* bus;	/* bus this device is on */
     struct starfabric_bus* subordinate;   /* bus this device bridges to */

     sg_dev_t*   sg_dev;		/* ptr. to sg_dev struct */

/* These should be up-top, since we expect these entries std */
     void		*sysdata;	/* hook for sys-specific extension */
     
     struct starfabric_driver *driver;	/* which driver has alloc'd this dev */
     void		*driver_data;	/* data private to the driver */
     
     sg_turn_path_t default_event_turn_path; /* default path for chip events */
     struct _get_port_path  event_get_port_path;     /* event path, port-path format */

     /* Link list to all event handlers */
     struct list_head	sec_list[SG_NUM_MAX_PEC_CODES];
     struct list_head	wr_msg_prot_id_0;
     
     /*
      * Instead of touching interrupt line and base address registers
      * directly, use the values stored here. They might be different!
      */
     unsigned int	irq;
     
     /* Memory, dma, interrupt resources */
     struct resource resource[STARFABRIC_DEV_CNT_RESOURCE]; 
     struct resource dma_resource[STARFABRIC_DEV_CNT_DMA];
     struct resource irq_resource[STARFABRIC_DEV_CNT_IRQ];
     
     char		name[80];	/* device name */
     
     struct proc_dir_entry *procent;	/* device entry in /proc/bus/starfabric */
};

typedef struct starfabric_dev starfabric_dev_t;

struct starfabric_driver {
     struct list_head node;
     char *name;
     const struct starfabric_device_id	*id_table;	/* NULL if wants all devices */
     sg_devdep_object_t		devdep_object;
     int (*probe)(struct starfabric_dev *dev, 
		  const struct starfabric_device_id *id); /* New device inserted */
     void (*remove)(struct starfabric_dev *dev);	/* Device removed (NULL if !hot-plugable) */
#ifdef not_yet

     void (*suspend)(struct starfabric_dev *dev);	/* Device suspended */
     void (*resume)(struct starfabric_dev *dev);	/* Device woken up */
#endif /* not_yet */
};


struct starfabric_bus {
     struct list_head		node;	/* node in list of buses */
     struct starfabric_bus	*parent; /* parent bus this bridge is on */
     struct list_head 		devices;/* list of devices on this bus */
     struct starfabric_dev	*self;	/* bridge device as seen by parent */
     struct resource	*resource[4];	/* addr space routed by this gateway */
     
     struct starfabric_ops	*ops;	/* configuration access functions */
     void		*sysdata;	/* hook for sys-specific extension */
     unsigned short	number;		/* bus number */

     unsigned short	local_fid_parent_bus_type; 
					/* id of local-fid's parent_bus_type */
     					/* to id local_fid_dev below...
					 * initially, PCI 
					 */
     struct _starfabric_instance_*	softc;  /* driver softc for this instance */
     

     void*		local_fid_dev; /* local-fid's parent-bus's dev struct --
					* pci-dev if parent bus is SG20xx
					*/
     struct proc_dir_entry *procdir;	/* dir entry in /proc/bus/starfabric */
     
     char		name[48];
     struct list_head	event_src_hash_table_head[SF_EVENT_SRC_HASH_SIZE];
     struct list_head*  mcast_wrack_table;

     int chip_event_emu; /* emu to send StarFabric architected chip events */

     /* 
      * Need a cache of these structs to deal with chip events
      * that require blocking/sleepable processing tasks; can't malloc
      * these structs since tasklets can't block/sleep in malloc call.
      */
     struct list_head	free_event_descs; /* free list of event descript. structs */
     struct list_head   event_descs;      /* queued events to be handled by task */

     struct tq_struct   event_tqueue;     /* task queue for blocking handlers */
     sg_fid_t*          mcast_src_fid;    /* ptr to src_fid's for mcast_grp_num */
};

#define SF_NUM_FREE_EVENT_DESCS 64

struct sf_event_desc {
     struct list_head	list;
     U32		emsg0;
     U32		emsg1;
     sg_dev_t*		sg_dev;
     void*		event_param;
};
typedef struct sf_event_desc sf_event_desc_t;

typedef struct starfabric_bus starfabric_bus_t;

#define starfabric_bus_b(n) list_entry(n, struct starfabric_bus, node)

extern struct list_head starfabric_root_buses;	/* list of all known STARFABRIC buses */
extern struct list_head starfabric_devices;	/* list of all devices */


/*
 * Error values that may be returned by STARFABRIC functions.
 */
#define STARFABRIC_SUCCESS		SG_SUCCESS
#define STARFABRIC_FUNC_NOT_SUPPORTED	0x81
#define STARFABRIC_BAD_VENDOR_ID	0x83
#define STARFABRIC_DEVICE_NOT_FOUND	0x86
#define STARFABRIC_BAD_REGISTER_NUMBER	0x87
#define STARFABRIC_SET_FAILED		0x88

/* Low-level architecture-dependent routines */

struct starfabric_ops {
     /* NOTE: these 2 may move up to pci_ops */
     /* per bus, dma mapping functions */
     /* TODO */
     /* per bus, intr. reg/de-reg. */

     /* TODO */
     /* per bus, readx, writex functions */
     int (*read_byte)(struct starfabric_dev *, int where, U8 *val);
     int (*read_word)(struct starfabric_dev *, int where, U16 *val);
     int (*read_dword)(struct starfabric_dev *, int where, U32 *val);
     int (*write_byte)(struct starfabric_dev *, int where, U8 val);
     int (*write_word)(struct starfabric_dev *, int where, U16 val);
     int (*write_dword)(struct starfabric_dev *, int where, U32 val);
};

/*
 * Per-StarFabric instance (often called per-StarFabric bus softc)
 */
typedef struct _starfabric_instance_ {
     sg_instance_t*	fab_instance;
     int		minor_num;
     starfabric_bus_t*  bus;
} starfabric_instance_t;

#define SG_NUM_INSTANCE_MAX 16

/*
 * Filesystem-related struct:
 *  -- keeps track of connections, resources, etc.
 *     used by a file-descriptor (user/applic.) in
 *     case the fd is suddenly torn down (segfault, kill'd, etc.)
 *     and the original caller doesn't make an explicit
 *     remove()-type operation.
 */
typedef struct _sf_fs_mcast_node_ {
     U32                          mcast_group_num;
     struct _sf_fs_mcast_node_* next;
} sf_fs_mcast_node_t;

typedef struct _starfabric_fs_struct_ {
     starfabric_instance_t* softc;
     sg_conn_node_t*        conn_head;
     sg_conn_node_t*        conn_tail;
     sf_fs_mcast_node_t*    mcast_head;
     sf_fs_mcast_node_t*    mcast_tail;
     /*
      * todo: add ptrs for bw, mmap mgmt/tracking
      */
} starfabric_fs_t;


/*
 * struct used to simplify mmap()/unmap() functionality
 */
typedef struct _starfabric_mmap_info_ {
     starfabric_instance_t* instance;
     sg_conn_handle_t       conn_handle;
} starfabric_mmap_info_t;


/* external functions available when STARFABRIC support is enabled */
#define CONFIG_STARFABRIC 1 /* jam here until Linux config updated with it */

#ifdef CONFIG_STARFABRIC

/* Generic STARFABRIC functions used internally */

int starfabric_init(void);
void starfabric_cleanup_module(void);

int starfabric_bus_exists(const struct list_head *list, int nr);
starfabric_bus_t*       starfabric_scan_bus(int bus, struct starfabric_ops *ops, void *sysdata);
struct starfabric_bus*	starfabric_alloc_primary_bus(int bus);
struct starfabric_dev*	starfabric_scan_slot(struct starfabric_dev *temp);
int			starfabric_proc_attach_device(struct starfabric_dev *dev);
int 			starfabric_proc_detach_device(struct starfabric_dev *dev);
void			starfabric_name_device(struct starfabric_dev *dev);
char *			starfabric_class_name(U32 sf_class);
void 			starfabric_read_bridge_bases(struct starfabric_bus *child);
struct resource *	starfabric_find_parent_resource(const struct starfabric_dev *dev, 
							struct resource *res);
int 			starfabric_configure_arch_events(struct starfabric_dev *dev);
int 			starfabric_unconfigure_arch_events(struct starfabric_dev *dev);
int 			starfabric_setup_device(struct starfabric_dev *dev);
/* ioctl support routines */
int sf_get_lfid_ioctl(int instance, sf_get_lfid_ioctl_t* ioctl);
int sf_get_drvr_version_ioctl(int instance, sf_get_drvr_version_ioctl_t* ioctl);
int sf_get_nxt_node_ioctl(int instance, sf_get_nxt_node_ioctl_t* ioctl);
int sf_get_nxt_conn_ioctl(int instance, sf_get_nxt_conn_ioctl_t* ioctl);
int sf_raw_reg_val_ioctl(int instance_num, int access_type,
			 sf_reg_val_ioctl_t* ioctl);
int sf_make_conn_ioctl(int instance, sf_make_conn_ioctl_t* ioctl);
int sf_remove_conn_ioctl(int instance, sf_remove_conn_ioctl_t* ioctl);
int sf_alloc_dst_ch_ioctl(int instance, sf_alloc_dst_ch_ioctl_t* ioctl);
int sf_dealloc_dst_ch_ioctl(int instance, sf_dealloc_dst_ch_ioctl_t* ioctl);
int sf_set_attr_conn_ioctl(int instance, sf_attr_conn_ioctl_t* ioctl);
int sf_get_path_ioctl(int instance, sf_get_path_ioctl_t* ioctl);
int sf_get_path_list_ioctl(int instance, sf_get_path_list_ioctl_t* ioctl);
int sf_get_port_path_ioctl(int instance, sf_get_port_path_ioctl_t* ioctl);
int sf_make_mcast_ioctl(int instance, sf_make_mcast_ioctl_t* ioctl);
int sf_remove_mcast_ioctl(int instance, sf_remove_mcast_ioctl_t* ioctl);
int sf_get_max_mcast_num_ioctl(int instance_num, sf_get_max_mcast_num_ioctl_t* arg);
int sf_get_nxt_mcast_group_ioctl(int instance_num, 
				 sf_get_nxt_mcast_group_ioctl_t* arg);
int sf_get_nxt_mcast_group_member_ioctl(int instance_num, 
					sf_get_nxt_mcast_group_member_ioctl_t* arg);
int sf_bw_reserv_ioctl(int instance, int reserv_mode, 
		       sf_bw_reserv_ioctl_t* ioctl);
int sf_bw_reserv_alloc_ioctl(int instance_num, sf_bw_reserv_ioctl_t* ioctl);
int sf_bw_reserv_free_ioctl(int instance_num, sf_bw_reserv_ioctl_t* ioctl);
int sf_make_conn_wr_msg_ioctl(int instance, sf_make_conn_wr_msg_ioctl_t* ioctl);
int sf_remove_conn_wr_msg_ioctl(int instance, sf_remove_conn_wr_msg_ioctl_t* ioctl);
int sf_send_wr_msg_ioctl(int instance, sf_send_wr_msg_ioctl_t* ioctl);
int sf_debug_ioctl(int instance_num, U32 debug_level);
/* NOTE: next fcn for debug-use only */
int sf_conn_access_ioctl(int instance_num, int access_type,
			 sg_conn_access_ioctl_t* u_ioctl);



/* Helper functions for low-level code (drivers/starfabric/setup-[bus,res].c) */

/* New-style probing supporting dynamic devices */
int			starfabric_register_driver(struct starfabric_driver *);
void			starfabric_unregister_driver(struct starfabric_driver *);
					    
starfabric_instance_t* starfabric_scan_fabric(sg_driver_entry_t, void* opctl);
void starfabric_configure(starfabric_bus_t* bus);

void starfabric_dev_setup_data_event(sg_dev_t* sg_dev, PS32 status);
S32  starfabric_fid_setup_data_event(int instance_num, sg_fid_t fid);
void starfabric_dev_teardown_data_event(sg_dev_t* sg_dev, PS32 status);
S32  starfabric_fid_teardown_data_event(int instance_num, sg_fid_t fid);

sf_event_hash_t* starfabric_get_event_hash_entry(starfabric_bus_t* bus, U32 emsg0) ;
S32 starfabric_register_dev_event_chip(starfabric_dev_t* dev, 
				       starfabric_pec_sec_callback_t* tbl,
				       int flags);
S32 starfabric_register_fid_event_chip(int instance_num, sg_fid_t fid, 
				       starfabric_pec_sec_callback_t* tbl,
				       int flags);
S32 starfabric_unregister_dev_event_chip(starfabric_dev_t* dev, 
					 starfabric_pec_sec_callback_t* tbl, 
					 int flags);
S32 starfabric_unregister_fid_event_chip(int instance_num, sg_fid_t fid,
					 starfabric_pec_sec_callback_t* tbl, 
					 int flags);
S32 starfabric_register_dev_wr_msg_event(starfabric_dev_t* dev, 
					 starfabric_wr_msg_callback_t* tbl,
					 int flags);
S32 starfabric_register_fid_wr_msg_event(int instance_num, sg_fid_t fid, 
					 starfabric_wr_msg_callback_t* tbl,
					 int flags);
S32 starfabric_unregister_dev_wr_msg_event(starfabric_dev_t* dev, 
					   starfabric_wr_msg_callback_t* tbl, 
					   int flags);
S32 starfabric_unregister_fid_wr_msg_event(int instance_num, sg_fid_t fid,
					   starfabric_wr_msg_callback_t* tbl, 
					   int flags);
void
starfabric_dispatch_event_chip(starfabric_bus_t* bus, U32 emsg0, U32 emsg1);

void
starfabric_default_event_dispatcher(U32 emsg0, U32 emsg1, 
				    sg_dev_t* sg_dev, void* event_param);

void
starfabric_evt_log(U32 evt_msg0, U32 evt_msg1,
		   sg_dev_t* sg_dev, void* event_param);
U32
starfabric_get_pec_sec(PU32 message);
void
starfabric_link_event_handler(U32 evt_msg0, U32 evt_msg1,
			      sg_dev_t* sg_dev, void* event_param);
void
starfabric_port_event_handler(U32 evt_msg0, U32 evt_msg1,
			      sg_dev_t* sg_dev, void* event_param);
void 
sf_conn_add_node (starfabric_fs_t* sf_fs, 
		  sg_conn_node_t*  tmp_conn, 
		  PS32             status);
sg_conn_node_t* 
sf_conn_remove_node(starfabric_fs_t* sf_fs,
		    sg_path_spec_t* path_spec,
		    U32 type);
#define SG_CONN_NODE_TYPE_CONN    1
#define SG_CONN_NODE_TYPE_DEST_CH 2

starfabric_instance_t*  starfabric_new_instance(void);
void                    starfabric_remove_instance(starfabric_instance_t*);
void                    starfabric_free_instances(void);
void starfabric_get_devdep_object(sg_devdep_object_t* devdep_object,
                                  sg_spc_hdr_t* spc);
void starfabric_configure_device(starfabric_dev_t* dev);
int  starfabric_announce_device(struct starfabric_driver *drv, 
                               struct starfabric_dev *dev);
void starfabric_remove_device(struct starfabric_dev *dev);

struct starfabric_driver *starfabric_dev_driver(const struct starfabric_dev *);
const 
struct starfabric_device_id *starfabric_match_device(const struct starfabric_device_id* ids,
						     const struct starfabric_dev *dev);
void starfabric_dissolve_fabric(starfabric_instance_t*);
void starfabric_unconfigure(starfabric_bus_t* bus);
void starfabric_insert_device(struct starfabric_dev *, struct starfabric_bus *);
void starfabric_remove_device(struct starfabric_dev *);

int starfabric_get_fab_instance(int, sg_instance_t**);
int starfabric_get_nxt_node(int, sg_get_nxt_node_ioctl_t*);
int starfabric_get_lfid(int, sg_get_lfid_ioctl_t*);
int starfabric_make_conn(int, sg_make_conn_ioctl_t*);
int starfabric_remove_conn(int, sg_remove_conn_ioctl_t*);
int starfabric_make_mcast(int, sg_make_mcast_ioctl_t*);
int starfabric_remove_mcast(int, sg_remove_mcast_ioctl_t*);
int starfabric_raw_reg_val(int, int, sg_reg_val_ioctl_t*);


#endif /* CONFIG_STARFABRIC */

/* Similar to the helpers above, these manipulate per-starfabric_dev
 * driver-specific data.  Currently stored as starfabric_dev::driver_data,
 * a void pointer, but it is not present on older kernels.
 */
/* 
 * Note: Don't "inline" these helper functions,
 *       EXPORT'd functions are provided to make porting to other
 *       (non-GNU-C) OS's simpler.
 */
void *starfabric_get_drvdata (struct starfabric_dev *sfdev);
void starfabric_set_drvdata (struct starfabric_dev *sfdev, void *data);


#endif /* __KERNEL__ */

/*
 */
#endif  /* __STARFABRIC_LINUX_H__ */
