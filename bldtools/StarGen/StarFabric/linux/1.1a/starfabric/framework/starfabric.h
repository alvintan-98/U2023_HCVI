#ifndef __STARFABRIC_LINUX_H__
#define __STARFABRIC_LINUX_H__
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
 * @(#)$RCSfile: starfabric.h,v $ $Revision: 1.22.2.3 $ (STARGEN) $Date: 2003/01/10 21:19:30 $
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

/* Someday... */
/* Do NOT change this table format without checking with the modutils
 * maintainer.  This is an ABI visible structure.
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
#define STARFABRIC_EVENT_SRC_HASH_SIZE SG_GRAPH_HASH_TABLE_SIZE

#define SG_SETUP_EVENT_KERNEL (0x01 << 31)
#define SG_SETUP_EVENT_USER   (SG_SETUP_EVENT_KERNEL >> 1)

#define SG_EVENT_PATH_MASK (SG_EXIT_PORT_MASK | SG_TC_MASK | SG_TURNS_MASK)
#define SG_EVENT_PATH_SHIFT 8

typedef void (*sf_callback_routine_t)(U32 msg_dw0, U32 msg_dw1, 
				      sg_dev_t* sg_dev, void* param);
typedef void (*sf_mcast_wrack_callback_routine_t)(U32 msg_dw0, U32 msg_dw1, 
						  U32 mcast_id, void* param);

/* Can have multiple callbacks registered per event (per PEC value) */
/* - kernel-level callback struct */
typedef struct _event_callback_t {
     struct _event_callback_t*	next;
     sf_callback_routine_t	callback;
} sf_event_callback_t;
/* - user-level callback/wakeup struct */
typedef struct _sf_event_wakeup_t {
     struct _event_wakeup_t*	next;
     sf_callback_routine_t	callback; /* tbd: probably wakeup_q* */
     void*			param;
} sf_event_wakeup_t;

typedef U16 starfabric_sec_list_t; /* a list of sec's is a list of U16's */
typedef struct _starfabric_pec_sec_callback {
     U32	pec;
     void*	callback;
     U16        num_sec;
     starfabric_sec_list_t*	sec_list; /* ptr to sec_num list to enable with this pec */
} starfabric_pec_callback_t;

/* set upper-most bit of PEC to 1 as tag/flag that no event-status/mask bit assoc. w/event */
#define SF_PEC_NO_EVENT_BIT(Pec) (0x80000000 | (Pec)) 
/* Helpful macros to register SEC list with given PEC */
#define SF_SEC_LIST_SIZE(Spec_list) (sizeof(Spec_list)/(sizeof(starfabric_sec_list_t)))
#define SF_SEC_LIST_SPEC(Spec_list) SF_SEC_LIST_SIZE(Spec_list),Spec_list

/*
 * Hash Table to map Event Message Path to FID, associated callbacks
 */
/* Note: use ptr. to array of callbacks since array will size to 256 bytes on 32-bit arch,
 *	 512 bytes on 64-bit arch, and another ptr & 32-bit would make an odd-sized
 *	 MALLOC for event_src_hash.
 *	 Also possible to share a single pec_callbacks array for some or all fids, if
 *	 environment/policy desired to go in that direction.
 */
typedef struct _starfabric_event_src_hash_ {
     struct list_head		list;
     /* Note: could have multiple paths to same StarFabric node/dev */
     sg_turn_path_t		path;
     /* sfdev could be sgdev, since os_handle in sgdev pts back to sfdev */
     struct starfabric_dev*	sf_dev;
     void*					param_k; /* one per dev */ 
     /* Ptrs to arrays of callback structs */
     sf_event_callback_t*	pec_callback_k; /* kernel-level */
     sf_event_wakeup_t*		pec_wakeup_u;   /* user-level signal/wakeup */
} sf_event_hash_t;

typedef struct _starfabric_mcast_wrack_callback {
     struct list_head		list;
     /* sfdev could be sgdev, since os_handle in sgdev pts back to sfdev */
     struct starfabric_dev*	sf_dev;
     void*			param; /* one per mcast_group_id */ 
     /* Ptrs callback routines */
     sf_mcast_wrack_callback_routine_t	callback_k; /* kernel-level */
     sf_mcast_wrack_callback_routine_t	wakeup_u;   /* user-level signal/wakeup */
} sf_mcast_wrack_callback_t;


/*
 * The starfabric_dev structure is used to describe STARFABRIC devices.
 */
struct starfabric_dev {
     struct list_head global_list; /* node in list of all STARFABRIC devices */
     struct list_head bus_list;		/* node in per-bus list */
     struct starfabric_bus* bus;	/* bus this device is on */
     struct starfabric_bus* subordinate;   /* bus this device bridges to */

/* These should be up-top, since we expect these entries std */
     void		*sysdata;	/* hook for sys-specific extension */
     
     struct starfabric_driver *driver;	/* which driver has alloc'd this dev */
     void		*driver_data;	/* data private to the driver */
     
     sf_event_callback_t* event_callback; /* ptr. to kernel event_handlers[]  */
     sf_event_wakeup_t*   event_wakeup;   /* ptr to user event_handlers[] */
     sg_turn_path_t event_turn_path;      /* pri. path for chip events */
     sg_turn_path_t alt_event_turn_path;  /* alt. path for chip events */
     sg_dev_t*   sg_dev;		/* ptr. to sg_dev struct */
     
     /* STARFABRIC header type -- in case we ever "have this problem" */
     U8		hdr_type;	
     
     /* device is compatible with these IDs */
     unsigned short vendor_compatible[STARFABRIC_DEV_CNT_COMPATIBLE];
     unsigned short device_compatible[STARFABRIC_DEV_CNT_COMPATIBLE];
     
     /*
      * Instead of touching interrupt line and base address registers
      * directly, use the values stored here. They might be different!
      */
     unsigned int	irq;
     
     /* I/O and memory regions + expansion ROMs */
     struct resource resource[STARFABRIC_DEV_CNT_RESOURCE]; 
     struct resource dma_resource[STARFABRIC_DEV_CNT_DMA];
     struct resource irq_resource[STARFABRIC_DEV_CNT_IRQ];
     
     char		name[80];	/* device name */
     char		slot_name[8];	/* slot name */
     
     struct proc_dir_entry *procent;	/* device entry in /proc/bus/starfabric */
     
     int (*activate)(struct starfabric_dev *dev);
     int (*deactivate)(struct starfabric_dev *dev);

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
#ifdef pci_way

     void (*suspend)(struct starfabric_dev *dev);	/* Device suspended */
     void (*resume)(struct starfabric_dev *dev);	/* Device woken up */
#endif /* pci_way */
};


struct starfabric_bus {
     struct list_head		node;	/* node in list of buses */
     struct starfabric_bus	*parent; /* parent bus this bridge is on */
#ifdef not_supported
     struct list_head 		children; /* list of child buses */
#endif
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
     
#ifdef not_supported
     unsigned char	primary;	/* number of primary bridge */
     unsigned char	secondary;	/* number of secondary bridge */
     unsigned char	subordinate;	/* max number of subordinate buses */
#endif
     
     char		name[48];
     struct list_head	event_src_hash_table_head[STARFABRIC_EVENT_SRC_HASH_SIZE];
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
int 			starfabric_setup_device(struct starfabric_dev *dev);

/* Helper functions for low-level code (drivers/starfabric/setup-[bus,res].c) */

/* New-style probing supporting dynamic devices */
int			starfabric_register_driver(struct starfabric_driver *);
void			starfabric_unregister_driver(struct starfabric_driver *);
					    
starfabric_instance_t* starfabric_scan_fabric(sg_driver_entry_t, void* opctl);
void starfabric_configure(starfabric_bus_t* bus);
void starfabric_get_dev_event_callbacks(starfabric_bus_t* bus,
					U32 emsg0, U32 emsg1, 
					sf_event_callback_t** pec_callback, 
					void** param,
					starfabric_dev_t** sf_dev,
					PS32 status);
S32 starfabric_dev_setup_event_chip(starfabric_dev_t* dev, 
				    starfabric_pec_callback_t* tbl, 
				    int flags);
S32 starfabric_fid_setup_event_chip(int instance_num, sg_fid_t fid, 
				    starfabric_pec_callback_t* tbl,
				    int flags);
S32 starfabric_dev_teardown_event_chip(starfabric_dev_t* dev, 
				       starfabric_pec_callback_t* tbl, 
				       int flags);
S32 starfabric_fid_teardown_event_chip(int instance_num, sg_fid_t fid,
				       starfabric_pec_callback_t* tbl, 
				       int flags);
void
starfabric_dispatch_event_chip(starfabric_bus_t* bus, U32 emsg0, U32 emsg1);

void
starfabric_default_event_dispatcher(U32 emsg0, U32 emsg1, 
				    sg_dev_t* sg_dev, void* event_param);
void
starfabric_evt_log(U32 evt_msg0, U32 evt_msg1,
		   sg_dev_t* sg_dev, void* event_param);
void
starfabric_link_event_handler(U32 evt_msg0, U32 evt_msg1,
			      sg_dev_t* sg_dev, void* event_param);
void
starfabric_port_event_handler(U32 evt_msg0, U32 evt_msg1,
			      sg_dev_t* sg_dev, void* event_param);


struct starfabric_driver *starfabric_dev_driver(const struct starfabric_dev *);
const 
struct starfabric_device_id *starfabric_match_device(const struct starfabric_device_id* ids,
						     const struct starfabric_dev *dev);
void starfabric_dissolve_fabric(starfabric_instance_t*);
void starfabric_unconfigure(starfabric_bus_t* bus);
void starfabric_insert_device(struct starfabric_dev *, struct starfabric_bus *);
void starfabric_remove_device(struct starfabric_dev *);

/* Generic STARFABRIC functions exported to StarFabric drivers */
#ifdef in_future_rev
struct starfabric_dev *starfabric_find_device (unsigned int vendor, unsigned int device, const struct starfabric_dev *from);
struct starfabric_dev *
starfabric_find_subsys (unsigned int vendor, unsigned int device,
			unsigned int ss_vendor, unsigned int ss_device,
			const struct starfabric_dev *from);
struct starfabric_dev *
starfabric_find_class (unsigned int sf_class, const struct starfabric_dev *from);
struct starfabric_dev *starfabric_find_slot (unsigned int bus, 
					     unsigned int devfn);
int starfabric_find_capability (struct starfabric_dev *dev, int cap);

int starfabric_enable_device(struct starfabric_dev *dev);
int starfabric_set_power_state(struct starfabric_dev *dev, int state);
int starfabric_assign_resource(struct starfabric_dev *dev, int i);


/* TBD.... */
int starfabric_claim_resource(struct starfabric_dev *, int);
void starfabric_assign_unassigned_resources(void);
void starfabric_sort_resources(struct starfabric_dev *, 
			       struct resource_list *, U32);
unsigned long starfabric_bridge_check_io(struct starfabric_dev *);
void starfabric_fixup_irqs(U8 (*)(struct starfabric_dev *, U8 *),
		    int (*)(struct starfabric_dev *, U8, U8));
#endif /* in_future_rev */
int starfabric_get_fab_instance(int, sg_instance_t**);
int starfabric_get_nxt_node(int, sg_get_nxt_node_ioctl_t*);
int starfabric_get_lfid(int, sg_get_lfid_ioctl_t*);
int starfabric_make_conn(int, sg_make_conn_ioctl_t*);
int starfabric_remove_conn(int, sg_remove_conn_ioctl_t*);
int starfabric_make_mcast(int, sg_make_mcast_ioctl_t*);
int starfabric_remove_mcast(int, sg_remove_mcast_ioctl_t*);
int starfabric_raw_reg_val(int, int, sg_reg_val_ioctl_t*);


#endif /* CONFIG_STARFABRIC */

/* these helpers provide future and backwards compatibility
 * for accessing popular STARFABRIC device info 
 */
#define starfabric_resource_start(dev,bar)   ((dev)->resource[(bar)].start)
#define starfabric_resource_end(dev,bar)     ((dev)->resource[(bar)].end)
#define starfabric_resource_flags(dev,bar)   ((dev)->resource[(bar)].flags)
#define starfabric_resource_len(dev,bar) \
	((starfabric_resource_start((dev),(bar)) == 0 &&	\
	  starfabric_resource_end((dev),(bar)) ==		\
	  starfabric_resource_start((dev),(bar))) ? 0 :	\
	  						\
	 (starfabric_resource_end((dev),(bar)) -		\
	  starfabric_resource_start((dev),(bar)) + 1))

/* Similar to the helpers above, these manipulate per-starfabric_dev
 * driver-specific data.  Currently stored as starfabric_dev::driver_data,
 * a void pointer, but it is not present on older kernels.
 */
/* 
 * Note: Unlike PCI, which used "inline" for these helper functions,
 *       EXPORT'd functions are provided to make porting to other
 *       (non-GNU-C) OS's simpler.
 */
void *starfabric_get_drvdata (struct starfabric_dev *sfdev);
void starfabric_set_drvdata (struct starfabric_dev *sfdev, void *data);


#endif /* __KERNEL__ */

/*
 */
#endif  /* __STARFABRIC_LINUX_H__ */
