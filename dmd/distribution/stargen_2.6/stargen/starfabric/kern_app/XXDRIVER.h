#ifndef __XXDRIVER_H__
#define __XXDRIVER_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: XXDRIVER.h,v $ $Revision: 1.1 $ (STARGEN) $Date: 2002/02/25 23:52:50 $
 */
#include <linux/ioport.h>
#include <linux/list.h>


/*
 * comment this out if OS provides a bcopy
 */
#define bzero(Buf,Size) memset((Buf), 0, (size_t)(Size))

/*
 * number of pseudo-driver/kernel-app instances supported
 */
#define XXDRIVER_NUM_INSTANCE_MAX 1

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
 * Error values that may be returned by XXDRIVER functions.
 */
#define XXDRIVER_SUCCESS		SG_SUCCESS
#define XXDRIVER_FUNC_NOT_SUPPORTED	0x81
#define XXDRIVER_BAD_VENDOR_ID	0x83
#define XXDRIVER_DEVICE_NOT_FOUND	0x86
#define XXDRIVER_BAD_REGISTER_NUMBER	0x87
#define XXDRIVER_SET_FAILED		0x88

/*
 * Per-XXDRIVER instance (often called per-XXDRIVER softc)
 */
typedef struct _XXDRIVER_instance_ {
     int		minor_num;
} XXDRIVER_instance_t;



/* external functions available when XXDRIVER support is enabled */
#define CONFIG_XXDRIVER 1 /* jam here until Linux config updated with it */

#ifdef CONFIG_XXDRIVER

/* Generic XXDRIVER functions used internally */

int XXDRIVER_init(void);
void XXDRIVER_cleanup_module(void);

#endif /* CONFIG_XXDRIVER */

#endif /* __KERNEL__ */

/*
 * HISTORY
 * $Log: XXDRIVER.h,v $
 * Revision 1.1  2002/02/25 23:52:50  dutile
 * File to help make a pseudo-driver/kernel module that deals with devices.
 *
 *
 * $EndLog$
 */
#endif  /* __XXDRIVER_H__ */
