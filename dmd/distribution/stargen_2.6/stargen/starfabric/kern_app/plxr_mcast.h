#ifndef __PLXR_MCAST_H__
#define __PLXR_MCAST_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: plxr_mcast.h,v $ $Revision: 1.2 $ (STARGEN) $Date: 2002/04/01 22:00:43 $
 */
#include <linux/ioport.h>
#include <linux/list.h>
#include <linux/sf_ioctl.h>
#include "../framework/starfabric.h"


/*
 * comment this out if OS provides a bcopy
 */
#define bzero(Buf,Size) memset((Buf), 0, (size_t)(Size))

/*
 * max. number of kernel-apps of this type supported
 */
#define PLXR_MCAST_NUM_INSTANCE_MAX 1

/*
 * size of buffer used to dma data into/out-of
 */
#define PLXR_MCAST_INIT_BUF_SIZE 128*1024

/*
 * macro to do user/kernel buffer (address) check
 * and perform appropriate copy_to_user/copy_from_user (if user buffer)
 * or memcpy (if kernel buffer).
 */
#include <asm/page_offset.h> /* for PAGE_OFFSET_RAW */
#define SF_BUF_COPY_TO(To, From, Size)		\
     if ((unsigned long)To & PAGE_OFFSET_RAW)	\
	  memcpy(To, From, (Size));		\
     else					\
	  if (copy_to_user(To, From, (Size)))	\
	     /* if >0, not all was copied */	\
	     return -EFAULT;

#define SF_BUF_COPY_FROM(To, From, Size) 	\
     if ((unsigned long)From & PAGE_OFFSET_RAW)	\
	  memcpy(To, From, (Size));		\
     else					\
	  if (copy_from_user(To, From, (Size)))	\
	     /* if >0, not all was copied */	\
	     return -EFAULT;


#ifdef __KERNEL__

/*
 * Error values that may be returned by plxr_mcast functions.
 */
#define PLXR_MCAST_SUCCESS		SG_SUCCESS
#define PLXR_MCAST_FUNC_NOT_SUPPORTED	0x81
#define PLXR_MCAST_BAD_VENDOR_ID	0x83
#define PLXR_MCAST_DEVICE_NOT_FOUND	0x86
#define PLXR_MCAST_BAD_REGISTER_NUMBER	0x87
#define PLXR_MCAST_SET_FAILED		0x88

/*
 * Per-plxr_mcast instance (often called per-plxr_mcast softc)
 */
typedef 
struct sfdev_list_ent {
     struct list_head		node;
     struct starfabric_dev*	sfdev;
} sfdev_list_ent_t;

typedef
struct plxr_list_ent {
     struct list_head	node;
     struct pci_dev*	pdev; /* pci_dev struct for a plxr */
     sg_fid_t		fid;  /* fid of leaf PCI bridge */
     sg_path_spec_t	src_path_spec; /* path spec for src-ch-based conn to plxr */
     void*		src_vaddr; /* vaddr for above conn-handle */
} plxr_list_ent_t;

typedef struct _plxr_mcast_instance_ {
     int		minor_num;
     U32		build_state;
     int		num_plxr_mcast; /* num plxr's mcast'd in this group */
     sg_fid_t		local_fid;
     sg_instance_t*	fab_instance;
     struct list_head	sfdev_list;
     struct list_head	plxr_list;
     sg_mcast_spec_t*	mcast_spec;
     void*		mcast_vaddr;
     U32		plxr_bit_mask;
     unsigned int*	init_buf_ptr;
} plxr_mcast_instance_t;

/*
 * Flags that indicate various constructions completed by plxr_mcast
 */
#define PLXR_MCAST_IOREMAP_MCAST_REGION		0x01
#define PLXR_MCAST_REQ_MCAST_REGION		0x02
#define PLXR_MCAST_INIT_BUF_ALLOCATED		0x04
#define PLXR_MCAST_GROUP_CREATED		0x08
#define PLXR_MCAST_SOFTC_ALLOCATED		0x10
#

/* external functions available when plxr_mcast support is enabled */
#define CONFIG_PLXR_MCAST 1 /* jam here until Linux config updated with it */

#ifdef CONFIG_PLXR_MCAST

/* Generic plxr_mcast functions used internally */

int plxr_mcast_init(void);
void plxr_mcast_cleanup_module(void);

#endif /* CONFIG_PLXR_MCAST */

#endif /* __KERNEL__ */

/*
 * HISTORY
 * $Log: plxr_mcast.h,v $
 * Revision 1.2  2002/04/01 22:00:43  dutile
 * (1) Add src-ch setup support
 * (2) Add softc-vars that allow proper cleanup when unloaded.
 *
 * Revision 1.1  2002/02/25 23:50:03  dutile
 * First rev.
 *
 *
 * $EndLog$
 */
#endif  /* __PLXR_MCAST_H__ */
