#ifndef __REG_ACCESS_H__
#define __REG_ACCESS_H__

/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: reg_access.h,v $ $Revision: 1.9 $ (StarGen) $Date: 2002/08/13 23:01:19 $
 */

#include "sgarch.h"



/* PCI Mem-mapped (CSR) space */

/* when handles are paddr's, need to get vaddr from kernel */
#ifdef SF_CONN_HANDLES_ARE_PHYSICAL
#define MEM_HANDLE_TO_VADDR(handle)	SF_PHANDLE_TO_VADDR(handle)
#define UNMAP_HANDLE_VADDR(va)		SF_UNMAP_VADDR(va)
#else
#define MEM_HANDLE_TO_VADDR(handle)	(void*)((unsigned long)(handle))
#define UNMAP_HANDLE_VADDR(va)
#endif


/* PCI IO-mapped CSR space */
#define REG_IO_TYPE void *
#define IO_HANDLE_TO_VADDR(handle)	(REG_IO_TYPE)handle

/* for now, to get to compile... */
#define CFG_HANDLE_TO_OFFSET(handle)	(U8)handle



/*
 * Register access jump/switch table
 */
typedef struct reg_access_sw {
     S8 (*reg_d8_mem_read)(sg_conn_handle_t handle, PU8 data);
     S8 (*reg_d16_mem_read)(sg_conn_handle_t handle, PU16 data);
     S8 (*reg_d32_mem_read)(sg_conn_handle_t handle, PU32 data);
     S8 (*reg_d64_mem_read)(sg_conn_handle_t handle, PU64 data);
     S8 (*reg_d8_mem_write)(sg_conn_handle_t handle, PU8 data);
     S8 (*reg_d16_mem_write)(sg_conn_handle_t handle, PU16 data);
     S8 (*reg_d32_mem_write)(sg_conn_handle_t handle, PU32 data);
     S8 (*reg_d64_mem_write)(sg_conn_handle_t handle, PU64 data);
     
     S8 (*reg_d8_io_read)(sg_conn_handle_t handle, PU8 data);
     S8 (*reg_d16_io_read)(sg_conn_handle_t handle, PU16 data);
     S8 (*reg_d32_io_read)(sg_conn_handle_t handle, PU32 data);
     S8 (*reg_d8_io_write)(sg_conn_handle_t handle, PU8 data);
     S8 (*reg_d16_io_write)(sg_conn_handle_t handle, PU16 data);
     S8 (*reg_d32_io_write)(sg_conn_handle_t handle, PU32 data);
     
     S8 (*reg_d8_cfg_read)(sg_conn_handle_t handle, PU8 data);
     S8 (*reg_d16_cfg_read)(sg_conn_handle_t handle, PU16 data);
     S8 (*reg_d32_cfg_read)(sg_conn_handle_t handle, PU32 data);
     S8 (*reg_d8_cfg_write)(sg_conn_handle_t handle, PU8 data);
     S8 (*reg_d16_cfg_write)(sg_conn_handle_t handle, PU16 data);
     S8 (*reg_d32_cfg_write)(sg_conn_handle_t handle, PU32 data);
} drvr_reg_access_sw_t;


/*
 * HISTORY
 * $Log: reg_access.h,v $
 * Revision 1.9  2002/08/13 23:01:19  dutile
 * Made ifdef phys_conn_handles into "real macro" of ifdef SF_CONN_HANDLES_ARE_PHYSICAL
 *
 * Revision 1.8  2002/08/08 20:22:24  dutile
 * Mods to accomodate macros in sgarch.h, reg_access.*
 *
 * Revision 1.7  2001/08/21 23:11:38  dutile
 * Remove all code related to socket-level reg. access simulation
 *
 * Revision 1.6  2001/04/30 16:36:22  dutile
 * minor cleanup, org changes
 *
 * Revision 1.5  2001/04/20 22:59:39  dutile
 * change sgfabric to starfabric
 *
 * Revision 1.4  2001/04/16 22:04:10  dutile
 * changes for ioctls
 *
 * Revision 1.3  2001/04/04 22:19:27  dutile
 * Mods for Linux 2.4 support
 *
 * Revision 1.2  2001/03/31 02:43:02  dutile
 * Updates due to use of sf_ioctl.h for StarFabric defines, structs.
 *
 * Revision 1.1  2001/03/09 21:46:52  dutile
 * First working version of makefile & driver
 *
 *
 * $EndLog$
 */

#endif

