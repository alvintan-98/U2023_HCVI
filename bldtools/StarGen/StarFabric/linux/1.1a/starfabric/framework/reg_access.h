#ifndef __REG_ACCESS_H__
#define __REG_ACCESS_H__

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
 */

#endif

