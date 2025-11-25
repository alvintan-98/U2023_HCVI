/*
 * ioctl.h
 *   IO control codes for nirlpk
 *
 * Copyright (c) 2012 National Instruments. All rights reserved.
 * License: NATIONAL INSTRUMENTS SOFTWARE LICENSE AGREEMENT
 *   Refer to "MHDDK License Agreement.pdf" in the root of this distribution.
 *
 */

#ifndef ___nirlpk_ioctl_h___
#define ___nirlpk_ioctl_h___

#include <linux/ioctl.h>

#define NIRLP_IOCTL_MAGIC   0xbb

#define _NIRLP_COMPAT_PHYS_ADDR_ 1
#define _NIRLP_COMPAT_ALLOC_DMA_ 2
#define _NIRLP_COMPAT_FREE_DMA_  3
#define _NIRLP_COMPAT_GET_BAR_   4
#define _NIRLP_COMPAT_GET_PORT_  5

#define NIRLP_IOCTL_GET_PHYSICAL_ADDRESS _IOWR(NIRLP_IOCTL_MAGIC, _NIRLP_COMPAT_PHYS_ADDR_, unsigned long)
#define NIRLP_IOCTL_ALLOCATE_DMA_BUFFER  _IOWR(NIRLP_IOCTL_MAGIC, _NIRLP_COMPAT_ALLOC_DMA_, unsigned long)
#define NIRLP_IOCTL_FREE_DMA_BUFFER      _IOW(NIRLP_IOCTL_MAGIC,  _NIRLP_COMPAT_FREE_DMA_, unsigned long)
#define NIRLP_IOCTL_GET_BAR_SIZE         _IOWR(NIRLP_IOCTL_MAGIC, _NIRLP_COMPAT_GET_BAR_, unsigned long)
#define NIRLP_IOCTL_GET_PORT_EDGE_STATE  _IOWR(NIRLP_IOCTL_MAGIC, _NIRLP_COMPAT_GET_PORT_, unsigned char)

#define NIRLP_IOCTL_MAX     5

#endif // ___nirlpk_ioctl_h___
