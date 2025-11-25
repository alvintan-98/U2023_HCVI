#ifndef __STARFABRIC_LINUX_H__
#define __STARFABRIC_LINUX_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: starfabric.h,v $ $Revision: 1.29 $ (STARGEN) $Date: 2004/07/08 22:01:35 $
 */
#include <linux/ioport.h>
#include <linux/list.h>
#include <linux/version.h>
#if LINUX_VERSION_CODE > KERNEL_VERSION(2,6,9)
#include <linux/semaphore.h>
#endif
#include <linux/fs.h>
#include "sgarch.h"


/* Calsoft : EXPORT_SYMBOL_NOVERS deprecated in 2.6 kernel */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0)
#define EXPORT_SYMBOL_NOVERS(sym) EXPORT_SYMBOL(sym)
#endif

/* StarGen edge device -- Star-PCI bridge -- SG2010 */
#ifndef PCI_VENDOR_ID_STARGEN
#define PCI_VENDOR_ID_STARGEN    0x9902
#define PCI_DEVICE_ID_SG20XX_PPB 0x0001
#define PCI_DEVICE_ID_SG20XX_GW  0x0002
#endif


/*
 * StarFabric Vendor & Device IDs
 *
 * TODO: make a separate starfabric_ids.h file for the following
 */
#define STARFABRIC_ANY_ID (~0)  /* thus, 0xFFF...FFF is reserved everywhere */


#define STARFABRIC_VENDOR_ID_STARGEN    0x0001
#define STARFABRIC_DEVICE_ID_SG20XX_GW  0x0001
#define STARFABRIC_DEVICE_ID_BAHAMA     0x0002

#define STARFABRIC_LOCAL_FID_PARENT_BUS_PCI     0x0001


/*
 * comment this out if OS provides a bcopy
 */
#ifndef bzero /* in case an OS defines it */
#define bzero(Buf,Size) memset((Buf), 0, (size_t)(Size))
#endif

/*
 * macro to do user/kernel buffer (address) check
 * and perform appropriate copy_to_user/copy_from_user (if user buffer)
 * or memcpy (if kernel buffer).
 */
#include <asm/page.h> /* for PAGE_OFFSET */
#define SF_BUF_COPY_TO(To, From, Size)          \
     if ((unsigned long)To & PAGE_OFFSET)       \
          memcpy(To, From, (Size));             \
     else                                       \
          if (copy_to_user(To, From, (Size)))   \
             /* if >0, not all was copied */    \
             return -EFAULT;

#define SF_BUF_COPY_FROM(To, From, Size)        \
     if ((unsigned long)From & PAGE_OFFSET)     \
          memcpy(To, From, (Size));             \
     else                                       \
          if (copy_from_user(To, From, (Size))) \
             /* if >0, not all was copied */    \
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
#define STARFABRIC_DEVICE_ID_VERSION    1       /* Version 1 table */

struct starfabric_device_id {
     unsigned int dev_id_version;       /* So kernel can id its rev. for modutils to id */
     unsigned int vendor, device;       /* Vendor and device ID or STARFABRIC_ANY_ID */
     unsigned int oem_vendor_driver;    /* OEM Vendor Driver ID 's or STARFABRIC_ANY_ID */
     unsigned int starprotocol_rev;     /* in case driver re-compiled for diff. protocol */
     unsigned int sf_class, class_mask; /* (class,subclass,prog-if) triplet */
     unsigned long driver_data;         /* Data private to the driver */
};


#ifdef __KERNEL__

#define STARFABRIC_DEV_CNT_COMPATIBLE   4
#define STARFABRIC_DEV_CNT_IRQ          2
#define STARFABRIC_DEV_CNT_DMA          2
#define STARFABRIC_DEV_CNT_RESOURCE     12

#define starfabric_dev_g(n) list_entry(n, struct starfabric_dev, global_list)
#define starfabric_dev_b(n) list_entry(n, struct starfabric_dev, bus_list)
#define starfabric_drv_g(n) list_entry(n, struct starfabric_driver, node)

#define starfabric_for_each_dev(dev)                            \
        for ( dev  = starfabric_dev_g(starfabric_devices.next); \
              dev != starfabric_dev_g(&starfabric_devices);     \
              dev  = starfabric_dev_g(dev->global_list.next))

#define starfabric_for_each_dev_reverse(dev)                    \
        for(dev  = starfabric_dev_g(starfabric_devices.prev);   \
            dev != starfabric_dev_g(&starfabric_devices);       \
            dev  = starfabric_dev_g(dev->global_list.prev))

#define starfabric_for_each_drvr(drv)                           \
        for ( drv  = starfabric_drv_g(starfabric_drivers.next); \
              drv != starfabric_drv_g(&starfabric_drivers);     \
              drv  = starfabric_drv_g(drv->node.next))

#define starfabric_for_each_bus_dev(bus, dev)                   \
        for ( dev  = starfabric_dev_g(bus->devices.next);       \
              dev != NULL;                                      \
              dev  = starfabric_dev_g(dev->bus_list.next))

#define SF_INVALID_PEC 0xFFFFFFFF
#define SF_INVALID_SEC 0xFFFFFFFF
#define SF_INVALID_EVENT_PATH 0xFFFFFFFF
#define SF_DEFAULT_CHIP_EVENT_COS SG_COS_PROVISIONING
#define SF_EVENT_SRC_HASH_SIZE SG_GRAPH_HASH_TABLE_SIZE
#define SF_EVENT_DEFAULT_TURN_PATH SF_INVALID_EVENT_PATH
#define SF_EVENT_FLAGS_ENABLE_EVENT     0x0001
#define SF_EVENT_FLAGS_DISABLE_EVENT    0x0002
#define SF_EVENT_FLAGS_SETUP_TABLES     0x0100
#define SF_EVENT_FLAGS_DISABLE_TABLES   0x0200
#define SF_MAX_WR_MSG_PROTOCOL_ID       7
#define SF_WR_MSG_PROTOCOL_ID_MASK      0x0007

#define SG_EVENT_PATH_MASK (SG_EXIT_PORT_MASK | SG_TC_MASK | SG_TURNS_MASK)
#define SG_EVENT_PATH_SHIFT 8

#define SF_WR_MSG_FLAG_SAME_DWORD       0x0010
#define SF_WR_MSG_FLAG_MASK_DWORD       0x0020
#define SF_WR_MSG_FLAG_ANY_DWORD        0x0040

#define SF_CALLBACK_FLAG_KERNEL 0x1
#define SF_CALLBACK_FLAG_USER   0x2

typedef void (*sf_callback_routine_t)(U32 msg_dw0, U32 msg_dw1, 
                                      sg_dev_t* sg_dev, void* param);
typedef void (*sf_mcast_wrack_callback_routine_t)(U32 msg_dw0, U32 msg_dw1, 
                                                  U32 mcast_id, void* param);

typedef U16 starfabric_sec_list_t; /* a list of sec's is a list of U16's */

/* Can have multiple callbacks registered per event (per PEC value) */
/* - kernel-level callback struct */
typedef struct _event_callback_t {
     struct list_head           list;
     sf_callback_routine_t      callback;
     void*                      param;
     U16                        flags;
     U16                        rsvd;
} sf_event_callback_t;

typedef struct _sf_event_sec_list {
     struct list_head           list;
     struct list_head           callback_list;
     U16                        flags;      /* architected sec format; full dword as sec */
     U16                        num_sec;
     starfabric_sec_list_t*     sec_list;   /* ptr to array of size num_sec */
} sf_event_sec_list_t;

typedef struct _sf_wr_msg_event_list {
     struct list_head           list;
     struct list_head           callback_list;
     U32                        msg_mask;
     U32                        msg_match;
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
     U32                        pec;
     void*                      callback;
     void*                      param;
     sg_turn_path_t             turn_path;
     U16                        flags;          /* user- or kernel-level callback */
     U16                        num_sec;
     starfabric_sec_list_t*     sec_list; /* ptr to num_sec array to enable with this pec */
} starfabric_pec_sec_callback_t;

typedef struct _starfabric_wr_msg_callback {
     U32                pec;
     U16                protocol_id;
     U16                flags;
     void*              callback;
     void*              param;
     sg_turn_path_t     turn_path;
     U32                msg_mask;
     U32                msg_match;
} starfabric_wr_msg_callback_t;

typedef struct _starfabric_mcast_wrack_callback {
     struct list_head           list;   /* list to sf_event_callback_t list */
} sf_mcast_wrack_callback_t;

/*
 * Hash Table to map Event Message Path to FID, associated callbacks
 */
typedef struct _starfabric_event_src_hash_ {
     struct list_head           list;
     sg_turn_path_t             path;   /* could have multiple paths to same sf_dev */
     struct starfabric_dev*     sf_dev;
} sf_event_hash_t;


/*
 * The starfabric_dev structure is used to describe STARFABRIC devices.
 */
struct starfabric_dev {
     struct list_head global_list; /* node in list of all STARFABRIC devices */
     struct list_head bus_list;         /* node in per-bus list */
     struct starfabric_bus* bus;        /* bus this device is on */
     struct starfabric_bus* subordinate;   /* bus this device bridges to */

     sg_dev_t*   sg_dev;                /* ptr. to sg_dev struct */

/* These should be up-top, since we expect these entries std */
     void               *sysdata;       /* hook for sys-specific extension */
     
     struct starfabric_driver *driver;  /* which driver has alloc'd this dev */
     void               *driver_data;   /* data private to the driver */
     
     sg_turn_path_t default_event_turn_path; /* default path for chip events */
     struct _get_port_path  event_get_port_path;     /* event path, port-path format */

     /* Link list to all event handlers */
     struct list_head   sec_list[SG_NUM_MAX_PEC_CODES];
     struct list_head   wr_msg_prot_id_0;
     
     /*
      * Instead of touching interrupt line and base address registers
      * directly, use the values stored here. They might be different!
      */
     unsigned int       irq;
     
     /* Memory, dma, interrupt resources */
     struct resource resource[STARFABRIC_DEV_CNT_RESOURCE]; 
     struct resource dma_resource[STARFABRIC_DEV_CNT_DMA];
     struct resource irq_resource[STARFABRIC_DEV_CNT_IRQ];
     
     char               name[80];       /* device name */
     
     struct proc_dir_entry *procent;    /* device entry in /proc/bus/starfabric */
};

typedef struct starfabric_dev starfabric_dev_t;

struct starfabric_driver {
     struct list_head node;
     char *name;
     const struct starfabric_device_id  *id_table;      /* NULL if wants all devices */
     sg_devdep_object_t         devdep_object;
     int (*probe)(struct starfabric_dev *dev, 
                  const struct starfabric_device_id *id); /* New device inserted */
     void (*remove)(struct starfabric_dev *dev);        /* Device removed (NULL if !hot-plugable) */
#ifdef not_yet

     void (*suspend)(struct starfabric_dev *dev);       /* Device suspended */
     void (*resume)(struct starfabric_dev *dev);        /* Device woken up */
#endif /* not_yet */
};


struct starfabric_bus {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0)
     struct work_struct   event_wqueue;     /* work queue for blocking handlers */
#endif
     struct list_head           node;   /* node in list of buses */
     struct starfabric_bus      *parent; /* parent bus this bridge is on */
     struct list_head           devices;/* list of devices on this bus */
     struct starfabric_dev      *self;  /* bridge device as seen by parent */
     struct resource    *resource[4];   /* addr space routed by this gateway */

     struct starfabric_ops      *ops;   /* configuration access functions */
     void               *sysdata;       /* hook for sys-specific extension */
     unsigned short     number;         /* bus number */

     unsigned short     local_fid_parent_bus_type; 
     /* id of local-fid's parent_bus_type */
     /* to id local_fid_dev below...
      * initially, PCI 
      */
     struct _starfabric_instance_*      softc;  /* driver softc for this instance */
     

     void*              local_fid_dev; /* local-fid's parent-bus's dev struct --
                                        * pci-dev if parent bus is SG20xx
                                        */
     struct proc_dir_entry *procdir;    /* dir entry in /proc/bus/starfabric */
     
     char               name[48];
     struct list_head   event_src_hash_table_head[SF_EVENT_SRC_HASH_SIZE];
     struct list_head*  mcast_wrack_table;

     int chip_event_emu; /* emu to send StarFabric architected chip events */

     /* 
      * Need a cache of these structs to deal with chip events
      * that require blocking/sleepable processing tasks; can't malloc
      * these structs since tasklets can't block/sleep in malloc call.
      */
     struct list_head   free_event_descs; /* free list of event descript. structs */
     struct list_head   event_descs;      /* queued events to be handled by task */

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,0)
     struct tq_struct   event_tqueue;     /* task queue for blocking handlers */
#endif
     sg_fid_t*          mcast_src_fid;    /* ptr to src_fid's for mcast_grp_num */
};

#define SF_NUM_FREE_EVENT_DESCS 64

struct sf_event_desc {
     struct list_head   list;
     U32                emsg0;
     U32                emsg1;
     sg_dev_t*          sg_dev;
     void*              event_param;
};
typedef struct sf_event_desc sf_event_desc_t;

typedef struct starfabric_bus starfabric_bus_t;

#define starfabric_bus_b(n) list_entry(n, struct starfabric_bus, node)

extern struct list_head starfabric_root_buses;  /* list of all known STARFABRIC buses */
extern struct list_head starfabric_devices;     /* list of all devices */


/*
 * Error values that may be returned by STARFABRIC functions.
 */
#define STARFABRIC_SUCCESS              SG_SUCCESS
#define STARFABRIC_FUNC_NOT_SUPPORTED   0x81
#define STARFABRIC_BAD_VENDOR_ID        0x83
#define STARFABRIC_DEVICE_NOT_FOUND     0x86
#define STARFABRIC_BAD_REGISTER_NUMBER  0x87
#define STARFABRIC_SET_FAILED           0x88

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
     sg_instance_t*     fab_instance;
     int                minor_num;
     starfabric_bus_t*  bus;
     struct semaphore   ioctl_sem;        /* semaphore used by ioctl calls only */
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
struct starfabric_bus*  starfabric_alloc_primary_bus(int bus);
struct starfabric_dev*  starfabric_scan_slot(struct starfabric_dev *temp);
int                     starfabric_proc_attach_device(struct starfabric_dev *dev);
int                     starfabric_proc_detach_device(struct starfabric_dev *dev);
void                    starfabric_name_device(struct starfabric_dev *dev);
char *                  starfabric_class_name(U32 sf_class);
void                    starfabric_read_bridge_bases(struct starfabric_bus *child);
struct resource *       starfabric_find_parent_resource(const struct starfabric_dev *dev, 
                                                        struct resource *res);
int                     starfabric_configure_arch_events(struct starfabric_dev *dev);
int                     starfabric_unconfigure_arch_events(struct starfabric_dev *dev);
int                     starfabric_setup_device(struct starfabric_dev *dev);
/* ioctl support routines */
int sf_get_lfid_ioctl(int instance, sf_get_lfid_ioctl_t* ioctl);
int sf_get_drvr_version_ioctl(int instance, sf_get_drvr_version_ioctl_t* ioctl);
int sf_get_nxt_node_ioctl(int instance, sf_get_nxt_node_ioctl_t* ioctl);
int sf_get_nxt_conn_ioctl(int instance, sf_get_nxt_conn_ioctl_t* ioctl);
int sf_raw_reg_val_ioctl(int instance_num, int access_type,
                         sf_reg_val_ioctl_t_64* ioctl, int user);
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
int                     starfabric_register_driver(struct starfabric_driver *);
void                    starfabric_unregister_driver(struct starfabric_driver *);
                                            
starfabric_instance_t* starfabric_scan_fabric(sg_driver_entry_t, void* opctl);
void starfabric_configure(starfabric_bus_t* bus);

void starfabric_dev_setup_data_event(starfabric_dev_t* sf_dev, PS32 status);
S32  starfabric_fid_setup_data_event(int instance_num, sg_fid_t fid);
void starfabric_dev_teardown_data_event(starfabric_dev_t* sf_dev, PS32 status);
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
int starfabric_raw_reg_val(int, int, sf_reg_val_ioctl_t_64*);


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
 * HISTORY
 * $Log: starfabric.h,v $
 * Revision 1.29  2004/07/08 22:01:35  dutile
 * merge to 1.2.3 release
 *
 * Revision 1.22.2.13.2.10  2004/04/26 22:13:26  dutile
 * minor tweak to enable PPC Linux support
 *
 * Revision 1.22.2.13.2.9  2004/04/13 18:23:14  dutile
 * indent, untabify
 *
 * Revision 1.22.2.13.2.8  2004/04/09 20:41:44  dutile
 * Semaphore-lock support for ioctl path
 *
 * Revision 1.22.2.13.2.7  2004/03/30 00:12:19  dutile
 * Change calling param for internal api starfabric_dev_[setup,teardown]_data_event from sg_dev to sf_dev.
 *
 * Revision 1.28  2004/02/03 21:40:21  dutile
 * port from v1.2.2 release
 *
 * Revision 1.22.2.13.2.6  2004/01/08 18:57:26  dutile
 * cleanup before 1.2.2 release
 *
 * Revision 1.22.2.13.2.5  2003/12/11 22:53:07  dutile
 * minor cleanup
 *
 * Revision 1.22.2.13.2.4  2003/12/05 23:19:42  dutile
 * Add fcn prototypes & defines needed for starfabric.c
 * & starfabric_drvr_cfg.c split-up & creation
 *
 * Revision 1.22.2.13.2.3  2003/11/20 21:27:21  dutile
 * add fcn prototypes
 *
 * Revision 1.22.2.13.2.2  2003/11/06 23:02:00  dutile
 * add get_port_path for reverse event-path logic
 *
 * Revision 1.22.2.13.2.1  2003/08/27 20:37:36  dutile
 * update fcn prototypes for alloc,dealloc dstch; fix mcast ioctls
 *
 * Revision 1.27  2003/08/01 20:44:27  dutile
 * merge v1.2-almost-v1.2.1
 *
 * Revision 1.22.2.13  2003/06/26 23:00:01  dutile
 * modified remove_conn_node api to support dest_ch's
 *
 * Revision 1.22.2.12  2003/06/18 14:51:46  dutile
 * Add ioctl fcn prototypes
 *
 * Revision 1.22.2.11  2003/06/06 20:08:19  dutile
 * (1) add link list of mcast_node's to file descriptor private struct,
 *     so mcast groups can be forcibly removed when an application exists
 *     without appropriate mcast_remove's.
 * (2) add mcast_src_fid array ptr to support above code
 *
 * Revision 1.22.2.10  2003/05/08 17:01:43  dutile
 * fix overlapping event flags
 *
 * Revision 1.22.2.9  2003/04/18 20:58:12  dutile
 * moved add/remove_conn_node fcn prototypes from starfabric.c to this file
 *
 * Revision 1.22.2.8  2003/04/17 21:44:55  dutile
 * Add struct for conn-mgmt in open/release
 *
 * Revision 1.22.2.7  2003/04/09 23:09:45  dutile
 * fcn prototype moves for VxWorks
 *
 * Revision 1.22.2.6  2003/04/01 22:39:30  dutile
 * Mods to enable wr_msg reg/unreg using pec_sec_callbark or
 * wr_msg_callback for protocol_id 1->7.
 * Remove default_wr_msg_event_dispatcher fcn_proto;
 * define in starfabric.c, only for testing purposes.
 *
 * Revision 1.22.2.5  2003/03/31 22:28:20  dutile
 * Bit definitions, structure changes, new fcn prototypes
 * to support write-messaging, i.e., 3-bit protocol id,
 * (nearly) full dword masking & dispatching.
 *
 * Revision 1.26  2003/03/21 18:25:01  dutile
 * Merge to sdk-1-1-linux-patches
 *
 * Revision 1.22.2.4  2003/03/17 22:36:09  dutile
 * Update for architected event setup & teardown
 *
 * Revision 1.25  2003/01/11 01:02:06  dutile
 * Merge to sdk-1-1-linux-patches
 *
 * Revision 1.22.2.3  2003/01/10 21:19:30  dutile
 * Add fid_setup_event_chip & fid_teardown_event_chip fcn prototypes
 *
 * Revision 1.24  2002/11/01 18:21:23  dutile
 * Merge to sdk-1-1-linux-patches
 *
 * Revision 1.22.2.2  2002/10/31 20:59:19  dutile
 * Added starfabric_port_event_handler fcn proto.
 * Increased delayed event processing queue from 16 to 64
 * since fragile link & port down events now going through this queue.
 *
 * Revision 1.23  2002/10/28 23:07:47  dutile
 * Merge from sdk-1-1-linux-patches
 *
 * Revision 1.22.2.1  2002/10/28 23:04:58  dutile
 * Add mmap_info{} struct to keep track of phys_conn_handles for
 * mmap'd connections.
 *
 * Revision 1.22  2002/08/19 20:57:57  dutile
 * Add event_turn_path elements to sf_dev struct
 *
 * Revision 1.21  2002/08/08 20:22:24  dutile
 * Mods to accomodate macros in sgarch.h, reg_access.*
 *
 * Revision 1.20  2002/08/07 22:07:41  dutile
 * (1) Added elements to sf_bus struct to support deferred event processing
 *     that may sleep (typically malloc) -- part of dynamic add node support.
 * (2) Function proto defs for dynamic add node support &
 *     common link event handler.
 *
 * Revision 1.19  2002/04/08 23:05:50  dutile
 * Change variable names "class" to "sf_class" to avoid compilation errors with C++.
 *
 * Revision 1.18  2002/04/01 22:16:23  dutile
 * Changed PAGE_OFFSET_RAW to PAGE_OFFSET
 *
 * Revision 1.17  2002/02/25 23:37:27  dutile
 * Cleaned up comments around chip-event setup/handling;
 * Added fcn protos for starfabric_*_() functions that allow
 *   kernel-level modules to access sf_*_ioctl() functions.
 * Added mcast_wrack data struct def. for mcast_wrack event handling.
 *
 * Revision 1.16  2002/01/25 01:10:09  dutile
 * (1) cleanup u8,u16,u32 -> U8,U16,U32
 * (2) add new &/or modified defines & structure defs wrt event setup
 *
 * Revision 1.15  2001/11/30 19:38:33  dutile
 * (1) Add starfabric_init() & starfabric_cleanup_module() fcn prototypes.
 * (2) Remove inline starfabric_[get,set]_data().
 *
 * Revision 1.14  2001/11/20 21:20:02  dutile
 * modified fast-path hash table to be doubly linked-list, vs singly-linked
 * added fcn prototypes for unconfigure, remove ops.
 *
 * Revision 1.13  2001/10/12 21:01:39  dutile
 * changes, additions for event handling
 *
 * Revision 1.12  2001/08/04 00:44:46  dutile
 * Changes to support making StarFabric bus driver PCI independent
 * and hw-(ARUBA-)independent.
 *
 * Revision 1.11  2001/06/29 13:28:33  dutile
 * Remove "prepare" interface from bus struct; hangover from pci bus struct port.
 *
 * Revision 1.10  2001/06/22 22:49:21  dutile
 * Minor mods in defines.
 *
 * Revision 1.9  2001/06/08 23:21:29  dutile
 * Added macro to handle memcpy/copy_[to,from]_user checks & calls.
 *
 * Revision 1.8  2001/06/01 20:40:55  dutile
 * Change storing of FPL's fab-instance in starfabric bus struct to
 * driver's softc struct.  Also add EXPORT of sg_malloc for dev-specific
 * modules (osdeva.c, osdevb.c).
 *
 * Revision 1.7  2001/05/26 01:54:59  dutile
 * Modifications to struct for 1st working rev of starfabric_bus & _dev.
 *
 * Revision 1.6  2001/04/30 16:36:13  dutile
 * minor cleanup, org changes
 *
 * Revision 1.5  2001/04/30 03:17:18  dutile
 * Lots of additions & mods for first hw;
 * numerous structs & fcn protos, etc. for bus-level support,
 * in PCI-style.
 *
 * Revision 1.4  2001/04/20 20:21:24  dutile
 * Renamed starfabric_framework to starfabric
 *
 * Revision 1.4  2001/03/31 02:43:45  dutile
 * Update due to use of sf_ioctl.h for StarFabric defines, structs.
 *
 * Revision 1.3  2001/03/09 21:46:52  dutile
 * First working version of makefile & driver
 *
 * Revision 1.2  2001/02/19 23:55:17  dutile
 * Added more defines to clean up s_f.c;
 * added new defines for reg-access module.
 *
 * Revision 1.1  2001/01/26 23:52:22  dutile
 * First rev, so driver can compile
 *
 *
 * $EndLog$
 */
#endif  /* __STARFABRIC_LINUX_H__ */

