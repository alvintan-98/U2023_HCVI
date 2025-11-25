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
 * @(#)$RCSfile: reg_access.h,v $ $Revision: 1.7 $ (StarGen) $Date: 2001/08/21 23:11:38 $
 */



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

